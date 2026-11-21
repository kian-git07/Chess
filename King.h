#ifndef KING_H
#define KING_H
#include "Piece.h"

class King : public Piece {
    public:
    Coord *generateValidMove();
    bool checkValidMove(Coord c) const;
};

#endif
