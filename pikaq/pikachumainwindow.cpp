#include "pikachumainwindow.h"
#include "ui_pikachumainwindow.h"
#include <QPainter>
#include <QUrl>
#include <QDir>
#include <QTime>
#include <QDesktopServices>
#include <QFileDialog>
#include <QAction>
#include <QMenu>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QProcess>
#include <QDateTime>
#include <QFileInfo>

PikachuMainWindow::PikachuMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , isHovered(false)
    , isDragging(false)
    , systemTrayIcon(new QSystemTrayIcon(this))
    , currentGifIndex(0)
    , gifSwitchTimer(new QTimer(this))
    , indicatorWidget(nullptr)
    , switchToShinChanBtn(nullptr)
    , currentInterface(ShinChanInterface)  // 程序启动先显示蜡笔小新
    , currentShinChanGifIndex(0)
    , soundPlayer(new QMediaPlayer(this))
    , systemInfoTimer(new QTimer(this))
    , pikachuContainer(nullptr)
    , shinChanContainer(nullptr)
{
    ui->setupUi(this);

    // 初始化界面组件
    initUI();
    initGIFs();  // 初始化皮卡丘GIF
    initShinChanInterface();  // 初始化蜡笔小新界面
    initSystemTray();
    qDebug() << "托盘图标加载成功:" << systemTrayIcon->isSystemTrayAvailable();
    qDebug() << "图标是否可见:" << systemTrayIcon->isVisible();

    // 连接信号槽
    connectSignals();

    // 启动系统信息更新定时器
    systemInfoTimer->start(1000);


    // 首次设置中央部件（选一个作为初始显示）
    setCentralWidget(shinChanContainer); // 例如默认显示皮卡丘界面
    shinChanContainer->show();
    pikachuContainer->hide(); // 初始隐藏另一个

    QScreen* screen = QGuiApplication::primaryScreen(); // 获取主屏幕
    if (screen) {
        QRect screenGeometry = screen->availableGeometry(); // 获取屏幕可用区域（排除任务栏）
        int x = screenGeometry.width() - this->width();     // 计算X坐标（屏幕右边界 - 窗口宽度）
        int y = screenGeometry.height() - this->height();   // 计算Y坐标（屏幕下边界 - 窗口高度）
        this->move(x, y); // 移动窗口到计算出的位置
    }
}

PikachuMainWindow::~PikachuMainWindow()
{
    qDeleteAll(gifMovies);
    qDeleteAll(shinChanMovies);
    delete ui;
}

void PikachuMainWindow::initUI()
{
    // 设置窗口属性
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint); // 无边框且置顶
    setAttribute(Qt::WA_TranslucentBackground); // 窗口背景透明
    setStyleSheet("background: transparent;"); // 全局背景透明

    setWindowTitle("桌面宠物");
    resize(800, 600);

    // 设置样式表
    setStyleSheet(R"(
        QPushButton {
            background-color: #FFD700;
            border-radius: 12px;
            padding: 8px 16px;
            font-weight: bold;
            color: #333;
            border: 2px solid #FFA500;
            font-size: 16px;
            transition: all 0.2s ease;
        }
        QPushButton:hover {
            background-color: #FFA500;
            color: white;
            transform: scale(1.05);
            box-shadow: 0 4px 8px rgba(0,0,0,0.2);
        }
        QPushButton:pressed {
            transform: scale(0.95);
        }
        QWidget#functionWidget {
            background-color: rgba(255, 255, 255, 0.9);
            border-radius: 10px;
            border: 2px solid #FFD700;
            padding: 8px;
        }
        QLabel {
            font-size: 16px;
            color: #333;
            background-color: transparent;
        }
        QToolButton {
            transition: all 0.2s ease;
        }
        QWidget#functionButtonContainer {
            background-color: rgba(255, 255, 255, 0.85);
            border-radius: 12px;
            padding: 10px;
            border: 2px solid #FFC107;
        }
        QLabel#systemInfoLabel {
            background-color: rgba(255, 255, 255, 0.7);
            padding: 4px 8px;
            border-radius: 6px;
            border: 1px solid #ddd;
        }
    )");
    qApp->setStyleSheet(R"(
    QMenu {
        background-color: black;
        color: white;
        border: 1px solid #ccc;
    }
    QMenu::item:selected {
        background-color: #4CAF50;
        color: white;
    }
)");
}
void PikachuMainWindow::initGIFs()
{
    // 清除现有布局中的所有GIF容器
    foreach (QWidget* widget, gifItemWidgets) {
        widget->hide();
        widget->deleteLater();
    }
    gifItemWidgets.clear();
    gifMovies.clear();

    functionButtonContainers.clear();

    // 功能按钮文本
    QStringList functionNames = {
        "聊天机器人",
        "音乐播放器",
        "五子棋小游戏"
    };

    // 皮卡丘GIF路径
    QStringList gifPaths = {
        ":/gif/1pp.gif",
        ":/gif/2pp.gif",
        ":/gif/3pp.gif",
    };

    // 创建主容器和主布局
    mainContainer = new QWidget(this);
    mainContainer->setObjectName("pikachuContainer");
    QVBoxLayout* mainLayout = new QVBoxLayout(mainContainer);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(10);

    // 创建GIF容器
    QWidget* gifContainer = new QWidget(this);
    gifContainer->setAttribute(Qt::WA_TranslucentBackground);
    gifContainer->setStyleSheet("background: transparent;");
    QHBoxLayout* containerLayout = new QHBoxLayout(gifContainer);
    containerLayout->setContentsMargins(0, 0, 0, 0);

    // 为每个GIF创建功能按钮容器
    for (int i = 0; i < gifPaths.size(); ++i) {
        // 创建一个垂直布局的容器，包含GIF和对应按钮
        QWidget* gifAndButtonsContainer = new QWidget(gifContainer);
        gifAndButtonsContainer->setAttribute(Qt::WA_TranslucentBackground);
        QVBoxLayout* vbLayout = new QVBoxLayout(gifAndButtonsContainer);
        vbLayout->setContentsMargins(0, 0, 0, 0);
        vbLayout->setSpacing(15);
        vbLayout->setAlignment(Qt::AlignCenter);

        // 创建GIF标签
        QLabel* gifLabel = new QLabel(gifAndButtonsContainer);
        gifLabel->setAttribute(Qt::WA_TranslucentBackground);
        gifLabel->setStyleSheet("border: none;");
        gifLabel->setAlignment(Qt::AlignCenter);

        QMovie* movie = new QMovie(gifPaths[i], QByteArray(), this);
        gifLabel->setMovie(movie);

        // 检查GIF文件是否有效并设置尺寸
        if (movie->fileName().isEmpty() || !QFile::exists(movie->fileName())) {
            qWarning() << "GIF file not found:" << movie->fileName();
        } else if (!movie->isValid()) {
            qWarning() << "Invalid GIF file:" << movie->fileName();
        } else {
            QSize originalSize = movie->scaledSize();
            if (!originalSize.isEmpty()) {
                QSize scaledSize = originalSize * 6;
                gifLabel->setFixedSize(scaledSize);
                movie->setScaledSize(scaledSize);
            }
        }

        movie->start();

        // 添加GIF到垂直布局
        vbLayout->addWidget(gifLabel, 0, Qt::AlignCenter);

        // 创建功能按钮容器
        QWidget* funcBtnContainer = new QWidget(gifAndButtonsContainer);
        funcBtnContainer->setObjectName("functionButtonContainer");
        funcBtnContainer->setAttribute(Qt::WA_TranslucentBackground);

        QHBoxLayout* funcLayout = new QHBoxLayout(funcBtnContainer);
        funcLayout->setContentsMargins(5, 5, 5, 5);
        funcLayout->setSpacing(10);
        funcLayout->setAlignment(Qt::AlignCenter);

        // 创建功能按钮
        QPushButton* funcButton = new QPushButton(functionNames[i], funcBtnContainer);
        // 为不同功能按钮设置不同的强调色
        QString styles[5] = {
            "background-color: #4CAF50; border-color: #388E3C;",
            "background-color: #2196F3; border-color: #1976D2;",
            "background-color: #FF5722; border-color: #E64A19;",
        };
        funcButton->setStyleSheet(QString("QPushButton { %1 }").arg(styles[i]) +
                                  "QPushButton:hover { box-shadow: 0 6px 12px rgba(0,0,0,0.25); }");
        funcButton->setFixedSize(140, 45);
        funcButton->setIcon(QIcon(QString(":/icons/icon_%1.png").arg(i+1)));
        funcButton->setIconSize(QSize(20, 20));
        funcButton->setToolTip(functionNames[i]);

        // 连接按钮点击事件
        connect(funcButton, &QPushButton::clicked, this, [=]() {
            onFunctionButtonClicked(i);
        });

        // 添加按钮到布局
        funcLayout->addWidget(funcButton);

        // 将功能按钮容器添加到垂直布局
        vbLayout->addWidget(funcBtnContainer, 0, Qt::AlignCenter);

        // 初始只显示第一个GIF及其按钮，其他隐藏
        gifAndButtonsContainer->setVisible(i == 0);

        containerLayout->addWidget(gifAndButtonsContainer, 0, Qt::AlignCenter);
        gifMovies.append(movie);
        gifItemWidgets.append(gifAndButtonsContainer);
        functionButtonContainers.append(funcBtnContainer);
    }

    // 创建指示器容器占位符
    QWidget* indicatorPlaceholder = new QWidget(this);
    indicatorPlaceholder->setAttribute(Qt::WA_TranslucentBackground);

    // 创建按钮容器（水平布局）
    QWidget* buttonContainer = new QWidget(this);
    buttonContainer->setAttribute(Qt::WA_TranslucentBackground);
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonContainer);
    buttonLayout->setContentsMargins(0, 0, 0, 0);
    buttonLayout->setSpacing(20);

    // 添加去蜡笔小新按钮
    switchToShinChanBtn = new QPushButton("去蜡笔小新", buttonContainer);
    switchToShinChanBtn->setStyleSheet("border: 2px solid #ffcc00; background-color: white; "
                                       "padding: 6px 16px; border-radius: 6px; font-size: 16px;");
    connect(switchToShinChanBtn, &QPushButton::clicked, this, &PikachuMainWindow::onSwitchToShinChanClicked);

    // 最小化按钮
    QPushButton* minButton = new QPushButton("最小化", buttonContainer);
    minButton->setStyleSheet("border: 2px solid #ffcc00; background-color: white; "
                             "padding: 6px 16px; border-radius: 6px; font-size: 16px;");
    connect(minButton, &QPushButton::clicked, this, &QWidget::showMinimized);

    // 关闭按钮
    QPushButton* closeButton = new QPushButton("关闭", buttonContainer);
    closeButton->setStyleSheet("border: 2px solid #ffcc00; background-color: white; "
                               "padding: 6px 16px; border-radius: 6px; font-size: 16px;");
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);

    // 添加按钮到按钮布局
    buttonLayout->addWidget(switchToShinChanBtn);
    buttonLayout->addWidget(minButton);
    buttonLayout->addWidget(closeButton);

    // 调整布局顺序
    mainLayout->addWidget(gifContainer, 1, Qt::AlignCenter);
    mainLayout->addWidget(indicatorPlaceholder, 0, Qt::AlignCenter);
    mainLayout->addWidget(buttonContainer, 0, Qt::AlignCenter);

    // 设置主窗口属性
    this->setStyleSheet("background-color: transparent;");
    this->setAttribute(Qt::WA_TranslucentBackground);
    this->setWindowFlags(Qt::FramelessWindowHint);

    // 初始化切换定时器，设置为3秒切换一次
    gifSwitchTimer->setInterval(3000); // 3000毫秒 = 3秒
    connect(gifSwitchTimer, &QTimer::timeout, this, &PikachuMainWindow::switchToNextGif);

    pikachuContainer = mainContainer;
    currentGifIndex = 0;

    initIndicators();
}

void PikachuMainWindow::initShinChanInterface()
{
    // 创建蜡笔小新主容器
    shinChanContainer = new QWidget(this);
    shinChanContainer->setAttribute(Qt::WA_TranslucentBackground);
    QVBoxLayout* mainLayout = new QVBoxLayout(shinChanContainer);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);
    mainLayout->setAlignment(Qt::AlignCenter);

    // 创建GIF标签
    shinChanGifLabel = new QLabel(shinChanContainer);
    shinChanGifLabel->setAttribute(Qt::WA_TranslucentBackground);
    shinChanGifLabel->setStyleSheet("border: none;");
    shinChanGifLabel->setAlignment(Qt::AlignCenter);
    shinChanGifLabel->installEventFilter(this);  // 安装事件过滤器以捕获点击事件

    // 加载蜡笔小新GIF
    QStringList shinChanGifPaths = {
        ":/gif/3x.gif",  // 初始显示的GIF
        ":/gif/4x.gif"   // 鼠标悬停时显示的GIF
    };

    for (const QString &path : shinChanGifPaths) {
        QMovie *movie = new QMovie(path, QByteArray(), this);
        shinChanMovies.append(movie);
        if (movie->isValid()) {
            movie->start();
        } else {
            qWarning() << "Invalid ShinChan GIF file:" << path;
        }
    }

    // 设置初始显示的GIF
    if (!shinChanMovies.isEmpty()) {
        shinChanGifLabel->setMovie(shinChanMovies[0]);
        QSize originalSize = shinChanMovies[0]->scaledSize();
        if (!originalSize.isEmpty()) {
            QSize scaledSize = originalSize * 6;
            shinChanGifLabel->setFixedSize(scaledSize);
            shinChanMovies[0]->setScaledSize(scaledSize);
            if (shinChanMovies.size() > 1) {
                shinChanMovies[1]->setScaledSize(scaledSize);
            }
        }
    }

    // 添加GIF到布局
    mainLayout->addWidget(shinChanGifLabel, 0, Qt::AlignCenter);

    // 创建系统信息标签
    QWidget* infoContainer = new QWidget(shinChanContainer);
    infoContainer->setAttribute(Qt::WA_TranslucentBackground);
    QHBoxLayout* infoLayout = new QHBoxLayout(infoContainer);
    infoLayout->setSpacing(20);
    infoLayout->setAlignment(Qt::AlignCenter);

    batteryLabel = new QLabel("电量: --%", infoContainer);
    batteryLabel->setObjectName("systemInfoLabel");
    cpuLabel = new QLabel("CPU: --%", infoContainer);
    cpuLabel->setObjectName("systemInfoLabel");

    infoLayout->addWidget(batteryLabel);
    infoLayout->addWidget(cpuLabel);
    mainLayout->addWidget(infoContainer, 0, Qt::AlignCenter);

    // 创建按钮容器
    QWidget* buttonContainer = new QWidget(shinChanContainer);
    buttonContainer->setAttribute(Qt::WA_TranslucentBackground);
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonContainer);
    buttonLayout->setContentsMargins(0, 0, 0, 0);
    buttonLayout->setSpacing(20);

    // 去皮卡丘按钮
    switchToPikachuBtn = new QPushButton("去皮卡丘", buttonContainer);
    switchToPikachuBtn->setStyleSheet("border: 2px solid #ffcc00; background-color: white; "
                                      "padding: 6px 16px; border-radius: 6px; font-size: 16px;");
    connect(switchToPikachuBtn, &QPushButton::clicked, this, &PikachuMainWindow::onSwitchToPikachuClicked);

    // 最小化按钮
    QPushButton* minButton = new QPushButton("最小化", buttonContainer);
    minButton->setStyleSheet("border: 2px solid #ffcc00; background-color: white; "
                             "padding: 6px 16px; border-radius: 6px; font-size: 16px;");
    connect(minButton, &QPushButton::clicked, this, &QWidget::showMinimized);

    // 关闭按钮
    QPushButton* closeButton = new QPushButton("关闭", buttonContainer);
    closeButton->setStyleSheet("border: 2px solid #ffcc00; background-color: white; "
                               "padding: 6px 16px; border-radius: 6px; font-size: 16px;");
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);

    buttonLayout->addWidget(switchToPikachuBtn);
    buttonLayout->addWidget(minButton);
    buttonLayout->addWidget(closeButton);

    mainLayout->addWidget(buttonContainer, 0, Qt::AlignCenter);

    // 设置声音播放器
    QString soundPath = "debug/shinchan_sound.mp3";
    soundPlayer->setMedia(QUrl::fromLocalFile(soundPath));
    soundPlayer->setVolume(50); // 设置音量为80（0-100）
    // 新增：检查文件是否存在
    QFile soundFile(soundPath);
    if (!soundFile.exists()) {
        qDebug() << "音频文件不存在！路径：" << QDir::currentPath() << "/" << soundPath;
    } else {
        qDebug() << "音频文件存在，路径：" << QFileInfo(soundFile).absoluteFilePath();
    }
    connect(soundPlayer, QOverload<QMediaPlayer::Error>::of(&QMediaPlayer::error),
            this, [=](QMediaPlayer::Error error) {
                qDebug() << "音频播放错误：" << soundPlayer->errorString();
            });
    // 连接系统信息更新信号
    connect(systemInfoTimer, &QTimer::timeout, this, &PikachuMainWindow::updateSystemInfo);

}

void PikachuMainWindow::updateIndicators()
{
    if (!indicatorButtons.isEmpty()) {
        for (int i = 0; i < indicatorButtons.size(); ++i) {
            indicatorButtons[i]->setChecked(i == currentGifIndex);
        }
    }
}

void PikachuMainWindow::switchToNextGif()
{
    if (currentInterface != PikachuInterface) return;

    // 隐藏当前显示的GIF
    if (currentGifIndex < gifItemWidgets.size()) {
        gifItemWidgets[currentGifIndex]->setVisible(false);
    }

    // 计算下一个要显示的GIF索引
    currentGifIndex = (currentGifIndex + 1) % gifItemWidgets.size();

    // 显示下一个GIF
    if (currentGifIndex < gifItemWidgets.size()) {
        gifItemWidgets[currentGifIndex]->setVisible(true);
        updateIndicators();
    }
}

void PikachuMainWindow::initIndicators()
{
    if (indicatorWidget) {
        indicatorWidget->deleteLater();
    }

    indicatorWidget = new QWidget(mainContainer);
    indicatorWidget->setAttribute(Qt::WA_TranslucentBackground);

    indicatorLayout = new QHBoxLayout(indicatorWidget);
    indicatorLayout->setSpacing(15);
    indicatorLayout->setAlignment(Qt::AlignCenter);
    indicatorLayout->setContentsMargins(0, 5, 0, 5);

    indicatorButtons.clear();

    for(int i = 0; i < gifMovies.size(); ++i) {
        QToolButton *indicator = new QToolButton(indicatorWidget);
        indicator->setFixedSize(18, 18);
        indicator->setStyleSheet("QToolButton { "
                                 "border-radius: 9px; "
                                 "background-color: #cccccc; "
                                 "}"
                                 "QToolButton:checked { "
                                 "background-color: #4CAF50; "
                                 "transform: scale(1.2);"
                                 "}");
        indicator->setCheckable(true);
        indicatorButtons.append(indicator);
        indicatorLayout->addWidget(indicator);

        connect(indicator, &QToolButton::clicked, this, [=]() {
            switchToGif(i);
        });
    }

    if(!indicatorButtons.isEmpty()) {
        indicatorButtons[0]->setChecked(true);
        currentGifIndex = 0;
    }

    if (mainContainer && mainContainer->layout()) { // mainContainer 是皮卡丘界面的主容器
        QVBoxLayout* mainLayout = qobject_cast<QVBoxLayout*>(mainContainer->layout());
        if (mainLayout && mainLayout->count() >= 2) {
            QWidget* placeholder = mainLayout->itemAt(1)->widget();
            if (placeholder) {
                mainLayout->replaceWidget(placeholder, indicatorWidget);
                placeholder->deleteLater();
            } else {
                mainLayout->insertWidget(1, indicatorWidget);
            }
        }
    }
}

void PikachuMainWindow::initSystemTray()
{
    systemTrayIcon->setIcon(QIcon(":/pikachu.jpg"));
    systemTrayIcon->setToolTip("桌面宠物");
    systemTrayIcon->show();

    QMenu *trayMenu = new QMenu(this);

    QAction *showAction = new QAction("显示", this);
    //connect(showAction, &QAction::triggered, this, &QWidget::showNormal);
    connect(showAction, &QAction::triggered, this, [this](){
        // 先确保窗口出来
        showNormal();
        // 再强行提到最前
        raise();
        activateWindow();
        // 如果做过置顶，重新刷一次置顶标志
        setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint);
        show();          // 刷标志后要重新 show
    });

    QAction *exitAction = new QAction("退出", this);
    connect(exitAction, &QAction::triggered, this, [](){
        // 0 是正常退出码，-1 也行
        std::exit(0);
    });

    trayMenu->addAction(showAction);
    trayMenu->addSeparator();
    trayMenu->addAction(exitAction);

    systemTrayIcon->setContextMenu(trayMenu);
}

void PikachuMainWindow::connectSignals()
{
    connect(systemTrayIcon, &QSystemTrayIcon::activated, this, &PikachuMainWindow::onSystemTrayActivated);

    // 确保定时器连接正确，设置为3秒切换一次
    disconnect(gifSwitchTimer, &QTimer::timeout, this, &PikachuMainWindow::switchToNextGif);
    connect(gifSwitchTimer, &QTimer::timeout, this, &PikachuMainWindow::switchToNextGif);
}

void PikachuMainWindow::switchToGif(int index)
{
    if(index < 0 || index >= gifMovies.size())
        return;

    if (currentGifIndex < gifItemWidgets.size()) {
        gifItemWidgets[currentGifIndex]->setVisible(false);
    }

    currentGifIndex = index;
    if (currentGifIndex < gifItemWidgets.size()) {
        gifItemWidgets[currentGifIndex]->setVisible(true);
    }

    updateIndicators();
}
// 封装启动外部程序的通用逻辑
void PikachuMainWindow::startExternalProgram(const QString& programPath, const QString& appName)
{
    QFileInfo fileInfo(programPath);

    if (fileInfo.exists() && fileInfo.isFile()) {
        bool started = QProcess::startDetached(programPath);
        if (!started) {
            QMessageBox msgBox;
            msgBox.setWindowTitle("启动失败");
            msgBox.setText("文件存在但无法启动，可能是权限问题或非可执行文件");
            msgBox.setIcon(QMessageBox::Warning);
            msgBox.setStyleSheet("background-color: white; color: black;");
            msgBox.exec();
        }
    } else {
        QMessageBox msgBox;
        msgBox.setWindowTitle("文件不存在");
        msgBox.setText(
            QString("未找到%1程序！\n").arg(appName) +
            "请确认以下路径是否正确：\n" +
            programPath + "\n\n" +
            "提示：需要将编译好的可执行文件放在指定目录下"
            );
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setStyleSheet("background-color: white; color: black;");
        msgBox.exec();
    }
}

void PikachuMainWindow::onFunctionButtonClicked(int index)
{
    QString functionNames[5] = {
        "聊天机器人",
        "音乐播放器",
        "五子棋小游戏"
    };
    // 定义每个功能对应的程序路径和名称
    struct AppInfo {
        QString path;
        QString name;
    };
    QList<AppInfo> apps = {
        { "E:/qt/pikaq/Chat/debug/Chat.exe", "聊天机器人" },
        { "E:/qt/pikaq/Local-Music-Player-master/build/Desktop_Qt_5_15_2_MinGW_64_bit-Debug/debug/LocalMusicPlayer.exe", "音乐播放器" },
        { "E:/qt/pikaq/GoBang_ByFF-main/debug/FivePointsChess.exe", "五子棋小游戏" }
    };

    if (index >= 0 && index < apps.size()) {
        startExternalProgram(apps[index].path, apps[index].name);
    } else {
        QMessageBox msgBox;
        msgBox.setWindowTitle("功能提示");
        msgBox.setText("该功能暂未实现");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setStyleSheet("background-color: white; color: black;");
        msgBox.exec();
    }
}

// 鼠标事件处理（窗口拖动）
void PikachuMainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragPosition = event->globalPos() - frameGeometry().topLeft();
        isDragging = true;
        event->accept();
    }
}

void PikachuMainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (isDragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPos() - dragPosition);
        event->accept();
    }
}

void PikachuMainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    isDragging = false;
}

// 绘图事件
void PikachuMainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
}

// 鼠标进入事件 - 蜡笔小新界面切换GIF
void PikachuMainWindow::enterEvent(QEvent *event)
{
    Q_UNUSED(event);
    isHovered = true;

    // 鼠标放到蜡笔小新上切换到另一张GIF
    if (currentInterface == ShinChanInterface && shinChanMovies.size() > 1) {
        currentShinChanGifIndex = 1;
        shinChanGifLabel->setMovie(shinChanMovies[1]);
    }
}

// 鼠标离开事件 - 蜡笔小新界面切换回原GIF
void PikachuMainWindow::leaveEvent(QEvent *event)
{
    Q_UNUSED(event);
    isHovered = false;

    // 鼠标离开蜡笔小新切换回原GIF
    if (currentInterface == ShinChanInterface && shinChanMovies.size() > 0) {
        currentShinChanGifIndex = 0;
        shinChanGifLabel->setMovie(shinChanMovies[0]);
    }
}

// 双击事件（切换置顶状态）
void PikachuMainWindow::mouseDoubleClickEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    Qt::WindowFlags flags = windowFlags();
    if (flags & Qt::WindowStaysOnTopHint) {
        setWindowFlags(flags & ~Qt::WindowStaysOnTopHint);
    } else {
        setWindowFlags(flags | Qt::WindowStaysOnTopHint);
    }
    show();
}

// 事件过滤器 - 捕获蜡笔小新GIF的点击事件
bool PikachuMainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == shinChanGifLabel && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            // 播放声音
            if (soundPlayer->state() == QMediaPlayer::PlayingState) {
                soundPlayer->stop();
            }
            soundPlayer->play();
            return true;
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

// 系统托盘激活事件
void PikachuMainWindow::onSystemTrayActivated(QSystemTrayIcon::ActivationReason reason)
{
    if (reason == QSystemTrayIcon::DoubleClick) {
        showNormal();
    }
}


// 切换到皮卡丘界面
void PikachuMainWindow::onSwitchToPikachuClicked()
{
    switchToInterface(PikachuInterface);
}

// 切换到蜡笔小新界面
void PikachuMainWindow::onSwitchToShinChanClicked()
{
    switchToInterface(ShinChanInterface);
}
void PikachuMainWindow::switchToInterface(InterfaceType type)
{
    if (type == currentInterface)
        return;

    QWidget *old = takeCentralWidget();

    if (type == PikachuInterface) {
        setCentralWidget(pikachuContainer);
        pikachuContainer->show(); // 显式显示皮卡丘容器
        gifSwitchTimer->start(3000);
    } else {
        setCentralWidget(shinChanContainer);
        shinChanContainer->show(); // 显式显示蜡笔小新容器
        gifSwitchTimer->stop();
    }

    currentInterface = type;
}
// 更新系统信息（电量和CPU）
void PikachuMainWindow::updateSystemInfo()
{
    // 更新电量信息
    int batteryLevel = getBatteryLevel();
    batteryLabel->setText(QString("电量: %1%").arg(batteryLevel));

    // 更新CPU信息
    float cpuUsage = getCpuUsage();
    cpuLabel->setText(QString("CPU: %1%").arg(cpuUsage, 0, 'f', 1));
}

// 获取CPU使用率
float PikachuMainWindow::getCpuUsage()
{
    static FILETIME lastIdleTime, lastKernelTime, lastUserTime;
    FILETIME idleTime, kernelTime, userTime;

    GetSystemTimes(&idleTime, &kernelTime, &userTime);

    if (lastIdleTime.dwLowDateTime == 0 && lastIdleTime.dwHighDateTime == 0) {
        lastIdleTime = idleTime;
        lastKernelTime = kernelTime;
        lastUserTime = userTime;
        return 0.0f;
    }

    ULARGE_INTEGER idle, kernel, user;
    idle.LowPart = lastIdleTime.dwLowDateTime;
    idle.HighPart = lastIdleTime.dwHighDateTime;

    kernel.LowPart = lastKernelTime.dwLowDateTime;
    kernel.HighPart = lastKernelTime.dwHighDateTime;

    user.LowPart = lastUserTime.dwLowDateTime;
    user.HighPart = lastUserTime.dwHighDateTime;

    ULARGE_INTEGER newIdle, newKernel, newUser;
    newIdle.LowPart = idleTime.dwLowDateTime;
    newIdle.HighPart = idleTime.dwHighDateTime;

    newKernel.LowPart = kernelTime.dwLowDateTime;
    newKernel.HighPart = kernelTime.dwHighDateTime;

    newUser.LowPart = userTime.dwLowDateTime;
    newUser.HighPart = userTime.dwHighDateTime;

    ULONGLONG idleDiff = newIdle.QuadPart - idle.QuadPart;
    ULONGLONG kernelDiff = newKernel.QuadPart - kernel.QuadPart;
    ULONGLONG userDiff = newUser.QuadPart - user.QuadPart;
    ULONGLONG totalDiff = kernelDiff + userDiff;

    lastIdleTime = idleTime;
    lastKernelTime = kernelTime;
    lastUserTime = userTime;

    if (totalDiff == 0) return 0.0f;
    return (totalDiff - idleDiff) * 100.0 / totalDiff;
}

// 获取电池电量
int PikachuMainWindow::getBatteryLevel()
{
    SYSTEM_POWER_STATUS status;
    if (GetSystemPowerStatus(&status)) {
        return status.BatteryLifePercent;
    }
    return -1;
}
