#include "FileDeTuiles.hpp"
#include "Position.hpp"

namespace bs {
/**
 * @class FileDeTuiles
 * @brief Gère la pioche de tuiles et la file d'attente.
 * Permet de piocher une tuile et de voir les N suivantes.
 */
FileDeTuiles::FileDeTuiles() {

}

void FileDeTuiles::initialize() {


    std::list<Position> shapeL;
    shapeL.push_back(Position(0, 0));
    shapeL.push_back(Position(0, 1));
    shapeL.push_back(Position(1, 0));

    std::list<Position> shapeI;
    shapeI.push_back(Position(0, 0));
    shapeI.push_back(Position(0, 1));
    shapeI.push_back(Position(0, 2));
    shapeI.push_back(Position(0, 3));


    std::list<Position> shapeT;
    shapeT.push_back(Position(0, 0));
    shapeT.push_back(Position(1, 0));
    shapeT.push_back(Position(2, 0));
    shapeT.push_back(Position(1, 1));


    std::list<Position> shapeS;
    shapeS.push_back(Position(0, 1));
    shapeS.push_back(Position(1, 1));
    shapeS.push_back(Position(1, 0));
    shapeS.push_back(Position(2, 0));


    std::list<Position> shapeSquare;
    shapeSquare.push_back(Position(0, 0));
    shapeSquare.push_back(Position(1, 0));
    shapeSquare.push_back(Position(0, 1));
    shapeSquare.push_back(Position(1, 1));


    for (int i = 0; i < 9; ++i) {
        m_tileQueue.push_back(Tile(i*5 + 0, shapeL));
        m_tileQueue.push_back(Tile(i*5 + 1, shapeI));
        m_tileQueue.push_back(Tile(i*5 + 2, shapeT));
        m_tileQueue.push_back(Tile(i*5 + 3, shapeS));
        m_tileQueue.push_back(Tile(i*5 + 4, shapeSquare));
    }
}

bool FileDeTuiles::isEmpty() const {
    return m_tileQueue.empty();
}


Tile FileDeTuiles::getNextTile() {
    if (isEmpty()) {
        return Tile( -1, std::list<Position>() );
    }

    Tile current = m_tileQueue.front();
    m_tileQueue.pop_front();

    return current;
}
/**
* @brief Affiche un aperçu des prochaines tuiles sans modifier la file.
* @param count Nombre de tuiles à visualiser
* @return Un vecteur contenant jusqu’à `count` objets Tile correspondant
aux prochaines tuiles dans la file.
*/
std::vector<Tile> FileDeTuiles::peekNextTiles(int count) const {
    std::vector<Tile> nextTiles;

    auto it = m_tileQueue.begin();

    for (int i = 0; i < count && it != m_tileQueue.end(); ++i) {
        nextTiles.push_back(*it);
        ++it;
    }

    return nextTiles;
}

}
