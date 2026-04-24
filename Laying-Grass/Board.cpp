#include "Board.hpp"
#include "Player.hpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>


namespace bs {
/**
 * @class Board
 * @brief Représente le plateau de jeu.
 * La classe Board est le cœur du jeu. Elle gère l’état complet du plateau
 */
Board::Board(int size) : m_size(size) {
    initializeGrid();
}

Board::~Board() {
    cleanupGrid();
}

void Board::initializeGrid() {
    m_grid.resize(m_size);
    for (int y = 0; y < m_size; ++y) {
        m_grid[y].resize(m_size);
        for (int x = 0; x < m_size; ++x) {
            m_grid[y][x] = new Cell();
        }
    }
}

void Board::cleanupGrid() {
    for (int y = 0; y < m_size; ++y) {
        for (int x = 0; x < m_size; ++x) {
            delete m_grid[y][x];
        }
    }
}

Cell* Board::getCellAt(const Position& pos) const {
    if (pos.m_x < 0 || pos.m_x >= m_size || pos.m_y < 0 || pos.m_y >= m_size) {
        return nullptr;
    }
    return m_grid[pos.m_y][pos.m_x];
}

void Board::displayBoard() const {
    std::cout << "\n=== Plateau de jeu ===\n    ";
    for (int x = 0; x < m_size; ++x)
        std::cout << (x % 10);
    std::cout << "\n";

    for (int y = 0; y < m_size; ++y) {
        std::cout << std::setw(2) << y << ": ";
        for (int x = 0; x < m_size; ++x) {
            Cell* cell = m_grid[y][x];

if (cell->getOwner() != nullptr) {
    char c = cell->getOwner()->getColor()[0];
    std::string color;

    switch (c) {
        case 'R': color = "\033[31m"; break; // rouge
        case 'B': color = "\033[34m"; break; // bleu
        case 'G': color = "\033[32m"; break; // vert
        case 'Y': color = "\033[33m"; break; // jaune
        case 'M': color = "\033[35m"; break; // magenta
        case 'C': color = "\033[36m"; break; // cyan
        case 'O': color = "\033[33m"; break; // orange ≈ jaune
        default:  color = "\033[37m"; break; // blanc
    }

    std::cout << color << c << "\033[0m";
}
 else if (cell->getType() == CellType::PIERRE) {
                std::cout << "#";
            } else if (cell->isBonus()) {
                std::cout << "?";
            } else {
                std::cout << ".";
            }
        }
        std::cout << "\n";
    }
}

bool Board::placeTile(const Tile& tile, const Position& pos, Player* player) {
    const std::list<Position>& shape = tile.getShape();

    for (const Position& part : shape) {
        Position boardPos(pos.m_x + part.m_x, pos.m_y + part.m_y);
        Cell* cell = getCellAt(boardPos);
        if (cell != nullptr) {
            cell->setOwner(player);
            if (!cell->isBonus()){
                cell->setType(CellType::HERBE);

            }
        }
    }
    return true;
}

std::vector<Cell*> Board::getNeighbors(const Position& pos) const {
    std::vector<Cell*> neighbors;

    Cell* top = getCellAt(Position(pos.m_x, pos.m_y - 1));
    if (top) neighbors.push_back(top);

    Cell* bottom = getCellAt(Position(pos.m_x, pos.m_y + 1));
    if (bottom) neighbors.push_back(bottom);

    Cell* left = getCellAt(Position(pos.m_x - 1, pos.m_y));
    if (left) neighbors.push_back(left);

    Cell* right = getCellAt(Position(pos.m_x + 1, pos.m_y));
    if (right) neighbors.push_back(right);

    return neighbors;
}
/**
* @brief Vérifie la validité du placement d'une tuile.
* @param tile Tuile à tester.
* @param pos Position
* @param player Joueur tentant le placement.
* @return Résultat de type PlacementResult.
*/
PlacementResult Board::checkPlacement(const Tile& tile, const Position& pos, const Player* player) const {

    bool touchesTerritoireAllie = false;
    const std::list<Position>& shape = tile.getShape();

    for (const Position& part : shape) {
        Position boardPos(pos.m_x + part.m_x, pos.m_y + part.m_y);
        Cell* cell = getCellAt(boardPos);

        if (cell == nullptr) {
            return PlacementResult::INVALID_BOUNDS;
        }

        if (cell->isOccupied()) {
            return PlacementResult::INVALID_OCCUPIED;
        }

        std::vector<Cell*> neighbors = getNeighbors(boardPos);
        for (Cell* neighborCell : neighbors) {
            if (neighborCell->getOwner() != nullptr) {

                if (neighborCell->getOwner() != player) {
                    return PlacementResult::INVALID_ENEMY;
                }

                if (neighborCell->getOwner() == player) {
                    touchesTerritoireAllie = true;
                }
            }
        }
    }


    if (!touchesTerritoireAllie) {
        return PlacementResult::INVALID_NO_TOUCH;
    }

    return PlacementResult::VALID;
}


void Board::placeStone(const Position& pos) {
    Cell* cell = getCellAt(pos);
    if (cell != nullptr && !cell->isOccupied()) {
        cell->setType(CellType::PIERRE);
    }
}

int Board::calculateLargestSquare(const Player* player) const {
    std::vector<std::vector<int>> dp(m_size, std::vector<int>(m_size, 0));
    int maxSize = 0;

    for (int y = 0; y < m_size; ++y) {
        for (int x = 0; x < m_size; ++x) {
            if (m_grid[y][x]->getOwner() != player) {
                dp[y][x] = 0;
            } else {
                if (y == 0 || x == 0) {
                    dp[y][x] = 1;
                } else {
                    dp[y][x] = 1 + std::min({
                        dp[y - 1][x],
                        dp[y][x - 1],
                        dp[y - 1][x - 1]
                    });
                }
                maxSize = std::max(maxSize, dp[y][x]);
            }
        }
    }
    return maxSize;
}
/**
* @brief Remplace une cellule existante par une nouvelle (ex : bonus).
* @param pos Position à remplacer.
* @param newCell Nouvelle cellule à insérer.
*/

void Board::replaceCell(const Position& pos, Cell* newCell) {
    if (pos.m_x < 0 || pos.m_x >= m_size || pos.m_y < 0 || pos.m_y >= m_size) {
        delete newCell;
        return;
    }

    Cell* oldCell = m_grid[pos.m_y][pos.m_x];
    delete oldCell;
    m_grid[pos.m_y][pos.m_x] = newCell;
}

/**
 * @brief Supprime une pierre et la remplace par une case vide.
 * @param pos la position a supprimer
 */
void Board::removeStone(const Position& pos) {
    Cell* cell = getCellAt(pos);

    if (cell != nullptr && cell->getType() == CellType::PIERRE) {
        cell->setType(CellType::VIDE);
    }
}


}
