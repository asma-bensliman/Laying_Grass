#pragma once
#include "BonusCell.hpp"
#include "Board.hpp"
#include "Player.hpp"

namespace bs {

/**
 * @class StoneBonus
 * @brief Bonus permettant de placer une tuile de pierre.
 */
class StoneBonus : public BonusCell {
public:
    explicit StoneBonus(const Position& pos);

    /**
     * @brief Applique l'effet : permet au joueur de placer une pierre.
     * On utilise 'override' pour s'assurer qu'on implémente
     * la bonne fonction de BonusCell (qui attend bs::Player et bs::Board).
     */
    void applyEffect(Player& player, Board& board) override;
};

}
