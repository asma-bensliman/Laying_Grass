#include "ExchangeBonus.hpp"
#include "Player.hpp"
#include "Board.hpp"
#include <iostream>

namespace bs {
ExchangeBonus::ExchangeBonus(const Position& pos)
    : BonusCell(pos) {
}

void ExchangeBonus::applyEffect(Player& player, Board& board) {
    std::cout << "Bonus d'échange activé ! Coupon ajouté à " << player.getName() << "\n";
    player.addCoupon();
}

}
