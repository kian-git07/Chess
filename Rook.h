#ifndef ROOK_H
#define ROOH_H
#include "Coord.h"
#include "Piece.h"

class Rook : public Piece {
    public:
        Coord *generateValidMove();
        bool checkValidMove(Coord c) const;
};

#endif
