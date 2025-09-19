#ifndef PIECE_H
#define PIECE_H

#include <QPoint>

class Piece
{
public:
    Piece();
    Piece(QPoint position, bool isBlack);
    ~Piece();

    QPoint getPosition() const { return m_position; }
    bool isBlack() const { return m_isBlack; }

private:
    QPoint m_position;  // 棋子在棋盘上的网格位置
    bool m_isBlack;     // 棋子颜色（true:黑色，false:白色）
};

#endif // PIECE_H
