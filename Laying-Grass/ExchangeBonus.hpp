#pragma once
#include "BonusCell.hpp"
#include "Board.hpp"
#include "Player.hpp"

namespace bs {

/**
 * @class ExchangeBonus
 * @brief Bonus qui donne un coupon au joueur.
 */
class ExchangeBonus : public BonusCell {
public:
    explicit ExchangeBonus(const Position& pos);

    /**
     * @brief Applique l'effet : ajoute un coupon au joueur.
     */
    void applyEffect(Player& player, Board& board) override;
};

}
