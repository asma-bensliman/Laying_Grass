#pragma once
namespace bs {

class Player;

/**
 * @enum CellType
 * @brief Définit ce que contient une cellule.
 */
enum class CellType {
    VIDE,
    HERBE,
    PIERRE,
    BONUS_COUPON,
    BONUS_PIERRE,
    BONUS_VOL
};

/**
 * @class Cell
 * @brief Représente UNE SEULE case sur le plateau de jeu.
 * C'est le composant de base de la grille.
 */
class Cell {
public:
    Cell();
    virtual ~Cell() = default;
    bool isOccupied() const;
    Player* getOwner() const;
    void setOwner(Player* player);
    CellType getType() const;
    void setType(CellType type);

    virtual bool isBonus() const;

protected:
    Player* m_owner;
    CellType m_type;
};

}
