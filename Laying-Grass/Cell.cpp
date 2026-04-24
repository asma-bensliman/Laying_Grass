#include "Cell.hpp"
#include "Player.hpp"
namespace bs {
/**
 * @class Cell
 * @brief Représente UNE SEULE case sur le plateau de jeu.
 * C'est le composant de base de la grille.
 */
Cell::Cell()
    : m_owner(nullptr), m_type(CellType::VIDE) {
}

bool Cell::isOccupied() const {
    return m_owner != nullptr || m_type == CellType::PIERRE;
}

Player* Cell::getOwner() const {
    return m_owner;
}

void Cell::setOwner(Player* player) {
    m_owner = player;
}

CellType Cell::getType() const {
    return m_type;
}

void Cell::setType(CellType type) {
    m_type = type;
}

bool Cell::isBonus() const {
    return false;
}

}
