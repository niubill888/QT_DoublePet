#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include "Piece.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// 棋盘常量定义
const int BOARD_EDGE = 1;       // 棋盘边缘留白（网格数）
const float GRID_SIZE = 50;     // 每个网格的边长（像素）
const int BOARD_SIZE = 14;      // 棋盘网格数量（14x14，实际为15x15落点）
const int PIECE_RADIUS = 20;    // 棋子半径（像素）

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    // 重写鼠标点击事件（处理落子）
    void mousePressEvent(QMouseEvent *event) override;
    // 重写绘图事件（刷新棋盘和棋子）
    void paintEvent(QPaintEvent *event) override;

private:
    void drawBoard();
    void drawExistingPieces();
    void drawCurrentPiece();
    void judgeWin(QPoint gridPos);
    int countSameColorInDirection(QPoint gridPos, int dx, int dy);

    Ui::MainWindow *ui;               // UI对象
    QVector<Piece> pieces;            // 存储所有已落子的容器
    bool currentTurnIsBlack;          // 当前回合是否为黑棋（true:黑棋，false:白棋）
};

#endif // MAINWINDOW_H
