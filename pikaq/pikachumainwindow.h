#ifndef PIKACHUMAINWINDOW_H
#define PIKACHUMAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QPixmap>
#include <QList>
#include <QPoint>
#include <QMediaPlayer>
#include <QSystemTrayIcon>
#include <QWidget>
#include <QPushButton>
#include <QMessageBox>
#include <QMovie>
#include <QProcess>
#include <QLabel>
#include <QToolButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMouseEvent>
#include <windows.h>
#include <QScreen>

QT_BEGIN_NAMESPACE
namespace Ui { class PikachuMainWindow; }
QT_END_NAMESPACE

class PikachuMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    PikachuMainWindow(QWidget *parent = nullptr);
    ~PikachuMainWindow();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void onSystemTrayActivated(QSystemTrayIcon::ActivationReason reason);
    void startExternalProgram(const QString&, const QString&);
    void onFunctionButtonClicked(int index);
    void updateIndicators();
    void switchToNextGif();
    void updateSystemInfo();
    void onSwitchToPikachuClicked();
    void onSwitchToShinChanClicked();

private:
    Ui::PikachuMainWindow *ui;
    bool isHovered;
    bool isDragging;
    QPoint dragPosition;

    // 系统托盘
    QSystemTrayIcon *systemTrayIcon;

    // 界面类型枚举
    enum InterfaceType {
        PikachuInterface,
        ShinChanInterface
    };
    InterfaceType currentInterface;

    // 皮卡丘GIF及对应功能按钮
    QList<QWidget*> gifItemWidgets;          // 每个GIF项的容器(包含GIF和按钮)
    QList<QMovie*> gifMovies;                // GIF动画对象
    QList<QPushButton*> functionButtons;     // 功能按钮
    QList<QString> functionButtonTexts;      // 功能按钮文本
    int currentGifIndex;                     // 当前显示的GIF索引
    QTimer *gifSwitchTimer;                  // GIF自动切换定时器
    QWidget* pikachuContainer;
    QWidget *mainContainer = nullptr;

    // 蜡笔小新相关
    QWidget *shinChanContainer;              // 蜡笔小新容器
    QLabel *shinChanGifLabel;                // 蜡笔小新GIF标签
    QList<QMovie*> shinChanMovies;           // 蜡笔小新GIF集合
    int currentShinChanGifIndex;             // 当前蜡笔小新GIF索引
    QMediaPlayer *soundPlayer;               // 声音播放器
    QPushButton *switchToPikachuBtn;         // 去皮卡丘按钮

    // 系统信息显示
    QLabel *batteryLabel;                    // 电量标签
    QLabel *cpuLabel;                        // CPU占用标签
    QTimer *systemInfoTimer;                 // 系统信息更新定时器

    // 功能按钮组
    QList<QWidget*> functionButtonContainers;

    // 切换指示器
    QWidget *indicatorWidget;                // 指示器容器
    QHBoxLayout *indicatorLayout;            // 指示器布局
    QList<QToolButton*> indicatorButtons;    // 指示器小圆圈

    // 功能窗口和按钮
    QPushButton *switchToShinChanBtn;        // 去蜡笔小新按钮

    // 初始化函数
    void initUI();
    void loadAnimationFrames();
    void initFunctionButtons();
    void initSystemTray();
    void initGIFs();
    void initIndicators();
    void connectSignals();
    void switchToGif(int index);

    // 蜡笔小新初始化函数
    void initShinChanInterface();

    // 界面切换函数
    void switchToInterface(InterfaceType type);

    // 系统信息获取函数
    float getCpuUsage();
    int getBatteryLevel();
};
#endif // PIKACHUMAINWINDOW_H
