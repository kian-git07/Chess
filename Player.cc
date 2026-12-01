#include "Player.h"
#include <iostream>

using namespace std;

bool Player::IsCheck(Board &board, const string &color, const Data *move){
    cout << "Made into check functions" << endl;
    auto &Tile = board.getBoard();
    string kingSym = (color == CONST::WHITE) ? CONST::W_KING : CONST::B_KING;

    for (int i = 0; i < Tile.size(); ++i){
        for (int j = 0; j < Tile[i].size(); ++j){
            Piece *p = Tile[i][j].getPiece();
            cout << "made past tile index" << endl;
            if (p == nullptr){ continue; }

            if (p->Sym() == kingSym){
                Coord kingPos{i, j};
                if (move != nullptr && kingPos == move->getFrom()) {
                    kingPos = move->getTo();
                }
                cout << "made past king pos check" << endl;
                return Piece::checkSquareAttacked(kingPos, color, Tile, move);
            }
        }
    }
    return false;
}