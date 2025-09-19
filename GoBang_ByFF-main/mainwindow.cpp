#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "qpainter.h"
#include "qevent.h"
#include "qpoint.h"
#include "qmessagebox.h"
#include <QDebug>
#include <QtMath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentTurnIsBlack(true)  // 初始黑棋先行
{
    ui->setupUi(this);
    setWindowTitle(tr("五子棋小游戏"));  // 设置窗口标题

    // 计算窗口大小：(网格数 + 2*边缘留白) * 网格边长
    resize((BOARD_SIZE + 2 * BOARD_EDGE) * GRID_SIZE,
           (BOARD_SIZE + 2 * BOARD_EDGE) * GRID_SIZE);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 绘图事件：刷新棋盘和棋子
void MainWindow::paintEvent(QPaintEvent *event)
{
    drawBoard();           // 绘制棋盘
    drawExistingPieces();  // 绘制已落棋子
    drawCurrentPiece();    // 绘制当前预览棋子

    update();  // 触发重绘（保证预览棋子随鼠标实时更新）
}

// 鼠标点击事件：处理落子逻辑
void MainWindow::mousePressEvent(QMouseEvent *event)
{
    qDebug() << "鼠标点击事件触发";

    // 将鼠标坐标转换为棋盘网格坐标（四舍五入取整）
    int gridX = qRound(event->pos().x() / GRID_SIZE);
    int gridY = qRound(event->pos().y() / GRID_SIZE);
    QPoint gridPos(gridX, gridY);

    qDebug() << "落子网格坐标：(" << gridX << "," << gridY << ")";

    // 检查该位置是否已有棋子
    for (const auto &piece : pieces) {
        if (piece.getPosition() == gridPos) {
            return;  // 已有棋子，不重复落子
        }
    }

    // 落子：添加新棋子到容器
    Piece newPiece(gridPos, currentTurnIsBlack);
    pieces.push_back(newPiece);

    // 判断是否获胜
    judgeWin(gridPos);
}

// 绘制棋盘（网格和星位）
void MainWindow::drawBoard()
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::HighQualityAntialiasing, true);  // 抗锯齿，使绘制更平滑

    // 设置画笔和画刷（棋盘底色为灰色，网格线为黑色）
    painter.setBrush(Qt::gray);
    painter.setPen(Qt::black);

    // 绘制14x14网格（实际落点为15x15）
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            // 计算网格左上角坐标：(边缘留白 + 网格索引) * 网格边长
            int x = (BOARD_EDGE + i) * GRID_SIZE;
            int y = (BOARD_EDGE + j) * GRID_SIZE;
            painter.drawRect(x, y, GRID_SIZE, GRID_SIZE);  // 绘制网格矩形
        }
    }

    // 绘制天元和星位（棋盘上的标记点）
    painter.setBrush(Qt::black);  // 星位为黑色小点
    // 天元（中心）
    painter.drawEllipse((BOARD_EDGE + 7) * GRID_SIZE - 2,
                        (BOARD_EDGE + 7) * GRID_SIZE - 2, 5, 5);
    // 四个星位
    painter.drawEllipse((BOARD_EDGE + 3) * GRID_SIZE - 2,
                        (BOARD_EDGE + 3) * GRID_SIZE - 2, 5, 5);
    painter.drawEllipse((BOARD_EDGE + 11) * GRID_SIZE - 2,
                        (BOARD_EDGE + 3) * GRID_SIZE - 2, 5, 5);
    painter.drawEllipse((BOARD_EDGE + 3) * GRID_SIZE - 2,
                        (BOARD_EDGE + 11) * GRID_SIZE - 2, 5, 5);
    painter.drawEllipse((BOARD_EDGE + 11) * GRID_SIZE - 2,
                        (BOARD_EDGE + 11) * GRID_SIZE - 2, 5, 5);
}

// 绘制已落下的棋子
void MainWindow::drawExistingPieces()
{
    QPainter painter(this);
    painter.setPen(Qt::black);  // 棋子边缘为黑色

    // 遍历所有已落棋子并绘制
    for (const auto &piece : pieces) {
        // 根据棋子颜色设置画刷
        if (piece.isBlack()) {
            painter.setBrush(Qt::black);  // 黑棋
        } else {
            painter.setBrush(Qt::white);  // 白棋
        }

        // 计算棋子中心坐标：网格坐标 * 网格边长
        QPoint center = piece.getPosition() * GRID_SIZE;
        // 绘制圆形棋子（半径为PIECE_RADIUS）
        painter.drawEllipse(center, PIECE_RADIUS, PIECE_RADIUS);
    }
}

// 绘制当前回合的预览棋子（随鼠标移动）
void MainWindow::drawCurrentPiece()
{
    QPainter painter(this);

    // 根据当前回合设置棋子颜色
    if (currentTurnIsBlack) {
        painter.setBrush(Qt::black);  // 黑棋回合
    } else {
        painter.setBrush(Qt::white);  // 白棋回合
    }
    painter.setPen(Qt::black);  // 棋子边缘为黑色

    // 获取鼠标在窗口中的坐标（转换全局坐标到窗口坐标）
    QPoint globalPos = QCursor::pos();
    QPoint windowPos = mapFromGlobal(globalPos);

    // 绘制预览棋子
    painter.drawEllipse(windowPos, PIECE_RADIUS, PIECE_RADIUS);
}

// 判断当前落子后是否获胜
void MainWindow::judgeWin(QPoint gridPos)
{
    qDebug() << "开始判断胜负";

    // 8个方向的增量（顺时针：右、右下、下、左下、左、左上、上、右上）
    int countRight = countSameColorInDirection(gridPos, 1, 0);    // 右
    int countLeft = countSameColorInDirection(gridPos, -1, 0);   // 左
    int countDownRight = countSameColorInDirection(gridPos, 1, 1);  // 右下
    int countUpLeft = countSameColorInDirection(gridPos, -1, -1);  // 左上
    int countDown = countSameColorInDirection(gridPos, 0, 1);     // 下
    int countUp = countSameColorInDirection(gridPos, 0, -1);      // 上
    int countDownLeft = countSameColorInDirection(gridPos, -1, 1); // 左下
    int countUpRight = countSameColorInDirection(gridPos, 1, -1);  // 右上

    // 输出各方向计数调试信息
    qDebug() << "水平方向：" << countRight << "+" << countLeft << "=" << countRight + countLeft;
    qDebug() << "右下-左上：" << countDownRight << "+" << countUpLeft << "=" << countDownRight + countUpLeft;
    qDebug() << "垂直方向：" << countDown << "+" << countUp << "=" << countDown + countUp;
    qDebug() << "左下-右上：" << countDownLeft << "+" << countUpRight << "=" << countDownLeft + countUpRight;

    // 任意方向连续同色棋子达到4个（加当前子共5个）则获胜
    if ((countRight + countLeft >= 4) ||
        (countDownRight + countUpLeft >= 4) ||
        (countDown + countUp >= 4) ||
        (countDownLeft + countUpRight >= 4)) {

        // 弹出获胜信息对话框
        if (currentTurnIsBlack) {
            QMessageBox::information(this, "游戏结束", "黑方获胜！", QMessageBox::Ok);
        } else {
            QMessageBox::information(this, "游戏结束", "白方获胜！", QMessageBox::Ok);
        }

        // 清空棋子，重新开始游戏
        pieces.clear();
        return;
    }

    // 未获胜则交换回合
    currentTurnIsBlack = !currentTurnIsBlack;
}

// 计算指定方向上连续的同色棋子数量
int MainWindow::countSameColorInDirection(QPoint gridPos, int dx, int dy)
{
    QPoint nextPos = gridPos;
    int count = 0;  // 同色棋子计数
    bool hasNext;   // 标记下一个位置是否有同色棋子

    do {
        hasNext = false;
        // 计算下一个位置坐标
        nextPos.rx() += dx;
        nextPos.ry() += dy;

        // 检查下一个位置是否有同色棋子
        for (const auto &piece : pieces) {
            if (piece.isBlack() == currentTurnIsBlack && piece.getPosition() == nextPos) {
                count++;
                hasNext = true;  // 找到同色棋子，继续检查下一个
                break;
            }
        }
    } while (hasNext);  // 直到没有同色棋子为止

    return count;
}
