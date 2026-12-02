#include <iostream>

#include "Constants.h"
#include "Player.h"

using namespace std;

bool Player::IsCheck(Board &board, const string &color, const Data *move){
    auto &Tile = board.getBoard();
    string kingSym = (color == CONST::WHITE) ? CONST::W_KING : CONST::B_KING;

    for (int i = 0; i < int(Tile.size()); ++i){
        for (int j = 0; j < int(Tile[i].size()); ++j){
            Piece *p = Tile[i][j].getPiece();
            if (p == nullptr){ continue; }

            if (p->Sym() == kingSym){
                Coord kingPos{i, j};
                if (move != nullptr && kingPos == move->getFrom()) {
                    kingPos = move->getTo();
                }
                return Piece::checkSquareAttacked(kingPos, color, Tile, move);
            }
        }
    }
    return false;
}