#ifndef QUEEN_H
#define QUEEN_H
#include "Piece.h"

using namespace std;

class Queen : public Piece {
    public:
    Coord *generateValidMove();
    bool checkValidMove(Coord c) const;
};

#endif
