#include <iostream>
#include "Position.hpp"
namespace bs{
    Position ::Position(int x , int y) : m_x(x), m_y(y) {}

    bool Position::equals(const Position& pos) const {
        return m_x == pos.m_x && m_y == pos.m_y;
    }

}
