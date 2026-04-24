#pragma once

#include <vector>
#include "Position.hpp"
#include "Cell.hpp"
#include "Tile.hpp"

namespace bs {

class Player;
/**
 * @enum PlacementResult
 * @brief Définit la validité du placement.
 */
enum class PlacementResult {
    VALID,
    INVALID_BOUNDS,
    INVALID_OCCUPIED,
    INVALID_ENEMY,
    INVALID_NO_TOUCH
};
/**
 * @class Board
 * @brief Représente le plateau de jeu.
 * La classe Board est le cœur du jeu. Elle gère l’état complet du plateau
 */
class Board {
public:
    explicit Board(int size = 20);
    ~Board();

    void displayBoard() const;
    PlacementResult checkPlacement(const Tile& tile, const Position& pos, const Player* player) const;
    bool placeTile(const Tile& tile, const Position& pos, Player* player);
    Cell* getCellAt(const Position& pos) const;
    void placeStone(const Position& pos);
    int calculateLargestSquare(const Player* player) const;
    void replaceCell(const Position& pos, Cell* newCell);
    void removeStone(const Position& pos);

private:
    void initializeGrid();
    void cleanupGrid();
    std::vector<Cell*> getNeighbors(const Position& pos) const;

    int m_size;
    std::vector<std::vector<Cell*>> m_grid;
};

}
