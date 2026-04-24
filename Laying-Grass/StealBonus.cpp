#include "StealBonus.hpp"
#include "Player.hpp"
#include "Board.hpp"
#include <iostream>

namespace bs {

StealBonus::StealBonus(const Position& pos)
    : BonusCell(pos) {
}

void StealBonus::applyEffect(Player& player, Board& board) {
    std::cout << player.getName() << " peut voler une tuile à un autre joueur !\n";
        std::cout << player.getName()
              << " peut voler une tuile à un autre joueur !" << std::endl;

    bool done = false;
    while (!done) {
        int x, y;
        std::cout << "Entrez la position X de la tuile à voler : ";
        std::cin >> x;
        std::cout << "Entrez la position Y de la tuile à voler : ";
        std::cin >> y;
        Position pos(x, y);

        Cell* target = board.getCellAt(pos);
        if (!target) {
            std::cout << "Coordonnées hors du plateau. Réessayez.\n";
            continue;
        }

        Player* owner = target->getOwner();
        if (owner == nullptr) {
            std::cout << "Cette case n'appartient à personne.\n";
            continue;
        }

        if (owner == &player) {
            std::cout << "Vous ne pouvez pas voler votre propre tuile.\n";
            continue;
        }
        target->setOwner(&player);
        std::cout << "Tuile volée à " << owner->getName()
                  << " en (" << x << "," << y << ") !\n";
        done = true;
    }
}

}
