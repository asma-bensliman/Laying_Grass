#pragma once

#include <vector>
#include <string>
#include "Board.hpp"
#include "Player.hpp"
#include "Tile.hpp"
#include "FileDeTuiles.hpp"

// Inclusions pour les classes de Bonus
#include "ExchangeBonus.hpp"
#include "StoneBonus.hpp"
#include "StealBonus.hpp"


namespace bs {

class Game {
public:
    Game(int boardSize = 20);
    ~Game();


    void run();

private:
    void setupPlayers();
    void initializeTiles();
    void placeStartingTiles();
    void playTurn(int turnNumber);
    void handlePlayerTurn(Player* player, Tile& tile);
    void announceWinner();
    void finalRound();
    void placeRandomBonuses(int exchangeCount, int stoneCount, int stealCount);
    void handleRemoveStone(Player* player);

private:
    Board* m_board;
    std::vector<Player*> m_players;
    FileDeTuiles m_tileQueue;
};

}
