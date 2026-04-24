#include "StoneBonus.hpp"
#include "Player.hpp"
#include "Board.hpp"
#include "Position.hpp"
#include <iostream>

namespace bs {


StoneBonus::StoneBonus(const Position& pos)
    : BonusCell(pos) {
}

void StoneBonus::applyEffect(Player& player, Board& board) {
    std::cout << player.getName() << " peut placer une tuile de pierre où il veut.\n";

    int x, y;
    bool placed = false;

    while (!placed) {
        std::cout << "Entrez la coordonnée X où placer la pierre : ";
        std::cin >> x;
        std::cout << "Entrez la coordonnée Y où placer la pierre : ";
        std::cin >> y;

        Position targetPos(x, y);
        Cell* targetCell = board.getCellAt(targetPos);

        if (targetCell == nullptr) {
            std::cout << "Erreur : Cette position est hors du plateau. Réessayez.\n";
        } else if (targetCell->isOccupied()) {
            std::cout << "Erreur : Cette case est déjà occupée. Réessayez.\n";
        } else {
            board.placeStone(targetPos);
            std::cout << "Pierre placée en (" << x << "," << y << ").\n";
            placed = true;
        }
    }
}

}
