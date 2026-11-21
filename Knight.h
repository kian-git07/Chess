#ifndef KNIGHT_H
#define KINGHT_H
#include "Piece.h"

class Knight : public Piece {
    public:
    Coord *generateValidMove();
    bool checkValidMove(Coord c) const;
};

#endif
