#include "Game.hpp"
#include "Player.hpp"
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include <ctime>

// Inclusions pour les classes de Bonus
#include "BonusCell.hpp"
#include "ExchangeBonus.hpp"
#include "StoneBonus.hpp"
#include "StealBonus.hpp"

namespace bs {

Game::Game(int boardSize) {
    m_board = new Board(boardSize);
}

Game::~Game() {
    delete m_board;
    for (Player* player : m_players) {
        delete player;
    }
}

/**
 * @brief Configure les joueurs avant le début du jeu.
 * - Demande le nombre de joueurs (2–9)
 * - Saisie du nom et de la couleur
 * - Initialise les coupons (2 par joueur)
 */
void Game::setupPlayers() {
    int playerCount = 0;
    while (playerCount < 2 || playerCount > 9) {
        std::cout << "Entrez le nombre de joueurs (2-9) : ";
        std::cin >> playerCount;
    }

    for (int i = 0; i < playerCount; ++i) {
        std::string name;
        std::string color;

        std::cout << "Entrez le nom du Joueur " << (i + 1) << " : ";
        std::cin >> name;

        std::cout << "Entrez la couleur (une seule lettre, ex: R, B, G) : ";
        std::cin >> color;

        m_players.push_back(new Player(name, color.substr(0, 1), 2)); // 2 coupons
        std::cout << "Joueur " << name << " (" << color.substr(0, 1) << ") ajouté !\n";
    }
}


void Game::initializeTiles() {
    std::cout << "Initialisation de la pioche de tuiles..." << std::endl;
    m_tileQueue.initialize();
}

/**
 * @brief Phase de placement initial des tuiles 1x1 pour chaque joueur.
 * - Chaque joueur choisit des coordonnées valides et empêche les placements sur les bords et sur un bonus.
 */
void Game::placeStartingTiles() {
    std::cout << "\n--- Phase de Placement Initial ---\n";

    std::list<Position> startShape;
    startShape.push_back(Position(0, 0));
    Tile startTile(0, startShape);

    for (Player* player : m_players) {
        int x, y;
        bool placed = false;

        while(!placed) {
            std::cout << player->getName() << ", entrez votre position X de départ : ";
            std::cin >> x;
            std::cout << player->getName() << ", entrez votre position Y de départ : ";
            std::cin >> y;
            Position startPos(x, y);

            Cell* cell = m_board->getCellAt(startPos);

            if (cell && !cell->isOccupied() && !cell->isBonus() && x > 0 && x < 19 && y > 0 && y < 19) {
                m_board->placeTile(startTile, startPos, player);
                placed = true;
                std::cout << "Tuile de départ placée en (" << x << "," << y << ").\n";
            } else {
                std::cout << "Position invalide, occupée, sur un bord, ou sur un bonus. Réessayez.\n";
            }
        }
    }
}


void Game::run() {
    setupPlayers();

    if (m_players.empty()) {
        std::cout << "Erreur : Aucun joueur n'a été ajouté." << std::endl;
        return;
    }
    int playerCount = m_players.size();
    int boardSize  = (playerCount <= 4 ? 20 : 30);

    delete m_board;
    m_board = new Board(boardSize);

    srand(static_cast<unsigned int>(time(NULL)));

    initializeTiles();

    int exchangeBonuses = static_cast<int>(m_players.size() * 1.5);
    int stoneBonuses = static_cast<int>(m_players.size() * 0.5) + 1;
    int stealBonuses = m_players.size();

    placeRandomBonuses(exchangeBonuses, stoneBonuses, stealBonuses);

    placeStartingTiles();
    m_board->displayBoard();

    for (int i = 0; i < 9; ++i) {
        playTurn(i + 1);
    }

    std::cout << "\n--- TOUR FINAL : Achat de tuiles 1x1 ---\n";
    finalRound();

    announceWinner();
}

/**
 * @brief Gère un tour complet
 * @param turnNumber Numéro du tour en cours
 */
void Game::playTurn(int turnNumber) {
    std::cout << "\n--- TOUR " << turnNumber << " / 9 ---\n";

    for (Player* player : m_players) {
        if (m_tileQueue.isEmpty()) {
            std::cout << "Erreur : La pioche est vide." << std::endl;
            return;
        }

        Tile currentTile = m_tileQueue.getNextTile();
        handlePlayerTurn(player, currentTile);
    }
}

void displayTileShape(const Tile& tile) {
    const auto& shape = tile.getShape();
    if (shape.empty()) return;
    int minX = 0, maxX = 0, minY = 0, maxY = 0;
    for (const auto& pos : shape) {
        if (pos.m_x < minX) minX = pos.m_x;
        if (pos.m_x > maxX) maxX = pos.m_x;
        if (pos.m_y < minY) minY = pos.m_y;
        if (pos.m_y > maxY) maxY = pos.m_y;
    }
    for (int y = minY; y <= maxY; ++y) {
        std::cout << "  ";
        for (int x = minX; x <= maxX; ++x) {
            bool found = false;
            for (const auto& pos : shape) {
                if (pos.m_x == x && pos.m_y == y) {
                    found = true;
                    break;
                }
            }
            std::cout << (found ? "X" : ".");
        }
        std::cout << "\n";
    }
}
void Game::handlePlayerTurn(Player* player, Tile& tile) {
    std::cout << "\nC'est au tour de " << player->getName() << " (" << player->getColor() << ").\n";

    bool turnOver = false;
    std::string input;

    while (!turnOver) {

        std::cout << "Current tile:\n";
        displayTileShape(tile);
        std::vector<Tile> nextTiles = m_tileQueue.peekNextTiles(5);
        std::cout << "Next tiles:\n";
        if (nextTiles.empty()) {
            std::cout << "  (Pioche vide)\n";
        } else {
            for (const auto& nextTile : nextTiles) {
                displayTileShape(nextTile);
                std::cout << "  ---\n";
            }
        }

        std::cout << "\nActions :\n";
        std::cout << "(p)lacer\n";
        std::cout << "(rd)roter droite\n";
        std::cout << "(rg)roter gauche\n";
        std::cout << "(f)lipper\n";
        std::cout << "(r180) rotation 180°\n";
        std::cout << "(f)lipper horizontal\n";
        std::cout << "(fV) flipper vertical\n";
        std::cout << "(e)changer - " << player->getCouponCount() << " disponible(s)\n";
        std::cout << "(x) Retirer une pierre (coûte 1 coupon)\n";
        std::cout << "(s)kip\n";
        std::cout << "Votre choix : ";

        std::cin >> input;

        if (input == "rd") {
            tile.rotateRight();
            std::cout << "Tuile tournée.\n";

        } if (input == "rg") {
            tile.rotateLeft();
            std::cout << "Tuile tournée.\n";

        } else if (input == "f") {
            tile.flip();
            std::cout << "Tuile retournée.\n";

        } else if (input == "s") {
            std::cout << player->getName() << " passe son tour.\n";
            turnOver = true;

        } else if (input == "r120") {
            tile.rotate180();
            std::cout << "Tuile tournée de 180°.\n";

        } else if (input == "fV") {
            tile.flipVertical();
            std::cout << "Tuile retournée verticalement.\n";
        }

         else if (input == "e") {
            if (player->getCouponCount() > 0) {
                if (m_tileQueue.isEmpty()) {
                    std::cout << "Impossible d'échanger, la pioche est vide.\n";
                } else {
                    player->useCoupon();
                    tile = m_tileQueue.getNextTile();
                    std::cout << "Tuile échangée ! Voici votre nouvelle tuile.\n";
                }
            } else {
                std::cout << "Vous n'avez plus de coupons d'échange !\n";
            }

        } else if (input == "x") {
            handleRemoveStone(player);

        } else if (input == "p") {
            int x, y;
            std::cout << "Entrez la coordonnée X : ";
            std::cin >> x;
            std::cout << "Entrez la coordonnée Y : ";
            std::cin >> y;
            Position pos(x, y);

            PlacementResult result = m_board->checkPlacement(tile, pos, player);

            switch (result) {
                case PlacementResult::VALID:

                    for (const auto& part : tile.getShape()) {
                        Position boardPos(pos.m_x + part.m_x, pos.m_y + part.m_y);
                        Cell* cell = m_board->getCellAt(boardPos);

                        if (cell && cell->isBonus() && cell->getOwner() == nullptr) {
                            std::cout << "\n*** BONUS ACTIVÉ EN (" << boardPos.m_x << "," << boardPos.m_y << ") ! ***\n";
                            BonusCell* bonus = dynamic_cast<BonusCell*>(cell);
                            if (bonus) {
                                bonus->applyEffect(*player, *m_board);
                            }
                        }
                    }

                    m_board->placeTile(tile, pos, player);
                    std::cout << "Tuile placée !\n";


                    m_board->displayBoard();
                    turnOver = true;
                    break;

                case PlacementResult::INVALID_BOUNDS:
                    std::cout << "--- PLACEMENT INVALIDE : La tuile sort du plateau.\n";
                    break;
                case PlacementResult::INVALID_OCCUPIED:
                    std::cout << "--- PLACEMENT INVALIDE : Une case est déjà occupée.\n";
                    break;
                case PlacementResult::INVALID_ENEMY:
                    std::cout << "--- PLACEMENT INVALIDE : La tuile touche un adversaire.\n";
                    break;
                case PlacementResult::INVALID_NO_TOUCH:
                    std::cout << "--- PLACEMENT INVALIDE : La tuile doit toucher votre territoire.\n";
                    break;
            }
        }
    }
}

void Game::announceWinner() {
    std::cout << "\n--- FIN DE LA PARTIE ---\n";

    Player* winner = nullptr;
    int maxScore = -1;

    for (Player* player : m_players) {
        int score = m_board->calculateLargestSquare(player);
        std::cout << "Score (plus grand carré) de " << player->getName() << " : " << score << "x" << score << "\n";

        if (score > maxScore) {
            maxScore = score;
            winner = player;
        }
    }

    if (winner != nullptr) {
        std::cout << "\nLe gagnant est " << winner->getName() << " !\n";
    } else {
        std::cout << "\nPas de gagnant.\n";
    }
}

void Game::finalRound() {
    std::list<Position> shape1x1;
    shape1x1.push_back(Position(0, 0));
    Tile tile1x1(100, shape1x1);

    for (Player* player : m_players) {
        std::string input;

        while (player->getCouponCount() > 0) {
            m_board->displayBoard();
            std::cout << "\n" << player->getName() << ", vous avez " << player->getCouponCount() << " coupon(s).\n";
            std::cout << "(p)lacer une tuile 1x1 (coûte 1 coupon) ou (s)kip : ";
            std::cin >> input;

            if (input == "s") {
                break;
            }

            if (input == "p") {
                int x, y;
                std::cout << "Entrez la coordonnée X : ";
                std::cin >> x;
                std::cout << "Entrez la coordonnée Y : ";
                std::cin >> y;
                Position pos(x, y);

                PlacementResult result = m_board->checkPlacement(tile1x1, pos, player);

                if (result == PlacementResult::VALID) {
                    player->useCoupon();
                    m_board->placeTile(tile1x1, pos, player);
                    std::cout << "Tuile 1x1 placée !\n";
                } else {
                    std::cout << "--- PLACEMENT INVALIDE ---\n";
                }
            }
        }
    }
}


void Game::placeRandomBonuses(int exchangeCount, int stoneCount, int stealCount) {
    std::cout << "Placement des " << (exchangeCount + stoneCount + stealCount) << " bonus aléatoires...\n";

    for(int i = 0; i < exchangeCount; ++i) {
        bool placed = false;
        while(!placed) {
            int x = rand() % 20;
            int y = rand() % 20;
            Position pos(x, y);
            if (x > 0 && x < 19 && y > 0 && y < 19 && !m_board->getCellAt(pos)->isOccupied() && !m_board->getCellAt(pos)->isBonus()) {
                m_board->replaceCell(pos, new ExchangeBonus(pos));
                placed = true;
            }
        }
    }

    for(int i = 0; i < stoneCount; ++i) {
        bool placed = false;
        while(!placed) {
            int x = rand() % 20;
            int y = rand() % 20;
            Position pos(x, y);
            if (x > 0 && x < 19 && y > 0 && y < 19 && !m_board->getCellAt(pos)->isOccupied() && !m_board->getCellAt(pos)->isBonus()) {
                m_board->replaceCell(pos, new StoneBonus(pos));
                placed = true;
            }
        }
    }

    for(int i = 0; i < stealCount; ++i) {
        bool placed = false;
        while(!placed) {
            int x = rand() % 20;
            int y = rand() % 20;
            Position pos(x, y);
            if (x > 0 && x < 19 && y > 0 && y < 19 && !m_board->getCellAt(pos)->isOccupied() && !m_board->getCellAt(pos)->isBonus()) {
                m_board->replaceCell(pos, new StealBonus(pos));
                placed = true;
            }
        }
    }
}

/**
 * @brief Permet à un joueur de retirer une pierre contre un coupon
 * @param player Référence du joueur actif

 */
void Game::handleRemoveStone(Player* player) {
    std::cout << "\nAction : Retirer une pierre (coûte 1 coupon).\n";

    if (player->getCouponCount() == 0) {
        std::cout << "Erreur : Vous n'avez pas de coupon.\n";
        return;
    }

    int x, y;
    std::cout << "Entrez la coordonnée X de la pierre à retirer : ";
    std::cin >> x;
    std::cout << "Entrez la coordonnée Y de la pierre à retirer : ";
    std::cin >> y;

    Position pos(x, y);
    Cell* cell = m_board->getCellAt(pos);

    if (cell && cell->getType() == CellType::PIERRE) {
        player->useCoupon();
        m_board->removeStone(pos);
        std::cout << "Pierre retirée en (" << x << "," << y << ") !\n";
        m_board->displayBoard();
    } else {
        std::cout << "Erreur : Il n'y a pas de pierre à cet endroit.\n";
    }
}

}
