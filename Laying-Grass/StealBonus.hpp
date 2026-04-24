#pragma once
#include "BonusCell.hpp"
#include "Board.hpp"
#include "Player.hpp"

namespace bs {

/**
 * @class StealBonus
 * @brief Bonus permettant de voler une tuile.
 */
class StealBonus : public BonusCell {
public:
    explicit StealBonus(const Position& pos);

    /**
     * @brief Applique l'effet : permet au joueur de voler une case.
     * On utilise 'override' pour s'assurer qu'on implémente
     * la bonne fonction de BonusCell (qui attend bs::Player et bs::Board).
     */
    void applyEffect(Player& player, Board& board) override;
};

} // namespace bs
