#ifndef PAWN_H
#define PAWN_H
#include "Piece.h"
class Pawn : public Piece {
    public:
    Coord *generateValidMove();
    bool checkValidMove(Coord c) const;
};

#endif
