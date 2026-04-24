#include "BonusCell.hpp"

namespace bs {

BonusCell::BonusCell(const Position& pos)
    : Cell(), m_position(pos) {
}


bool BonusCell::isBonus() const {
    return true;
}

}
