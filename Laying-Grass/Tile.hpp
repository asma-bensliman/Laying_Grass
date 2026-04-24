#pragma once
#include <list>
#include "Position.hpp"

namespace bs {

/**
 * @class Tile
 * @brief Représente un modèle de forme (un polyomino).
 *
 * Une tuile est un "patron". Elle est définie par une liste
 * de coordonnées relatives. Elle ne sait PAS qui la possède
 * ni où elle est placée sur le plateau.
 */
class Tile {
public:
    /**
     * @brief Construit une tuile à partir d'une liste de positions relatives.
     * @param id L'identifiant de la tuile.
     * @param shape La liste des positions (ex: (0,0), (0,1), (1,1)).
     */
    Tile(int id, const std::list<Position>& shape);

    const std::list<Position>& getShape() const;
    void rotateRight();
    void rotateLeft();
    void flip();
    void rotate180();
    void flipVertical();

private:
    int m_id;
    std::list<Position> m_shape;
};

}
