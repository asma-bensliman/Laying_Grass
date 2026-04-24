#pragma once
#include <list>
#include <string>

namespace bs {

class Tile;

/**
 * @class Player
 * Représente un joueur.
 *
 * Le joueur connaît ses infos (nom, couleur), ses coupons,
 * et les tuiles qu'il a utilisées (juste pour l'historique).
 * Il NE SAIT PAS où se trouve son territoire.
 */
class Player {
public:
    explicit Player(const std::string& name,
                    const std::string& color,
                    int coupons = 1);

    const std::string& getName() const;
    const std::string& getColor() const;

    void useCoupon();
    void addCoupon();
    int getCouponCount() const;
    void addTileToHistory(Tile* t);
    int getTotalTilesUsed() const;

private:
    std::string m_name;
    std::string m_color;
    int m_coupons;
    std::list<Tile*> m_usedTiles;

};

}
