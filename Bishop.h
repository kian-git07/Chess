#ifndef BISHOP_H
#define BISHIP_H
#include "Piece.h"

class Bishop : public Piece {
    public:
    Coord *generateValidMove() const;
    bool checkValidMove(const Coord c) const;
};

#endif
