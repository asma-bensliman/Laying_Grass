#include "Player.hpp"
#include "Tile.hpp"
#include <iostream>

namespace bs {

    Player::Player(const std::string& name, const std::string& color, int coupons)
        : m_name(name), m_color(color), m_coupons(coupons) {}

    void Player::useCoupon() {
        if (m_coupons > 0) {
            m_coupons -= 1;
        }
    }

    void Player::addCoupon() {
        m_coupons += 1;
    }

    int Player::getCouponCount() const {
        return m_coupons;
    }

    void Player::addTileToHistory(Tile* t) {
        if (t != nullptr) {
            m_usedTiles.push_back(t);
        }
    }

    int Player::getTotalTilesUsed() const {
        return static_cast<int>(m_usedTiles.size());
    }

    const std::string& Player::getName() const {
        return m_name;
    }

    const std::string& Player::getColor() const {
        return m_color;
    }


}
