#pragma once

namespace bs {

/**
 * @class Position
 * Représente une position sur le plateau de jeu (coordonnées x, y).
 */
class Position {
public:
    Position(int x = 0, int y = 0);
    bool equals(const Position& pos) const;
    int m_x;
    int m_y;
};

}
