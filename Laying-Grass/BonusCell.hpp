#pragma once
#include "Cell.hpp"
#include "Position.hpp"

namespace bs {

class Player;
class Board;

/**
 * @class BonusCell
 * @brief Classe abstraite pour TOUTES les cases bonus.
 *
 * Elle hérite de 'Cell'. Cela signifie qu'un BonusCell EST
 * une Cellule, mais avec des pouvoirs en plus.
 * On peut la stocker directement dans la grille m_grid du Board.
 */
class BonusCell : public Cell {
public:
    explicit BonusCell(const Position& pos);
    bool isBonus() const override;

    /**
     * @brief Applique l'effet du bonus au joueur.
     * C'est la fonction que toutes les sous-classes
     */
    virtual void applyEffect(Player& player, Board& board) = 0;

protected:
    Position m_position;
};

}
