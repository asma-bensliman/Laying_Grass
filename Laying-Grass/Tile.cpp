#include "Tile.hpp"

namespace bs {

Tile::Tile(int id, const std::list<Position>& shape)
    : m_id(id), m_shape(shape) {
}

const std::list<Position>& Tile::getShape() const {
    return m_shape;
}

void Tile::rotateRight() {
    for (Position& pos : m_shape) {
        int new_x = pos.m_y;
        int new_y = -pos.m_x;
        pos.m_x = new_x;
        pos.m_y = new_y;
    }
}

void Tile::rotateLeft() {
    for (Position& pos : m_shape) {
        int new_x = -pos.m_y;
        int new_y = pos.m_x;
        pos.m_x = new_x;
        pos.m_y = new_y;
    }
}

void Tile::flip() {
    for (Position& pos : m_shape) {
        pos.m_x = -pos.m_x;
    }
}
void Tile::rotate180() {
    for (Position& pos : m_shape) {
        pos.m_x = -pos.m_x;
        pos.m_y = -pos.m_y;
    }
}

void Tile::flipVertical() {
    for (Position& pos : m_shape) {
        pos.m_y = -pos.m_y;
    }
}


}
