#pragma once

#include <list>
#include <vector>
#include "Tile.hpp"
#include "Position.hpp"

namespace bs {
/**
 * @class FileDeTuiles
 * @brief Gère la pioche de tuiles et la file d'attente.
 * Permet de piocher une tuile et de voir les N suivantes.
 */
class FileDeTuiles {
public:
    FileDeTuiles();
    void initialize();
    bool isEmpty() const;
    Tile getNextTile();
    std::vector<Tile> peekNextTiles(int count) const;

private:
    std::list<Tile> m_tileQueue;
};

}
