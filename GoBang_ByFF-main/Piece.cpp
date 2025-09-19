#include "Piece.h"

// 默认构造函数
Piece::Piece()
    : m_position(QPoint(0, 0)), m_isBlack(true)
{
}

// 带参构造函数：初始化位置和颜色
Piece::Piece(QPoint position, bool isBlack)
    : m_position(position), m_isBlack(isBlack)
{
}

// 析构函数
Piece::~Piece()
{
}
