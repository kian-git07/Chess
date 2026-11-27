#ifndef PAWN_H
#define PAWN_H
#include <vector>
#include "Piece.h"
#include "coord.h"

class Pawn : public Piece {
    public:
    Pawn(string color, Coord coord);
    vector<Coord> generateValidMoves(vector<vector<Tile>> board) const;
    bool checkValidMove(Coord c) const;
};

#endif
