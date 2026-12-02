#ifndef MOVES_H
#define MOVES_H

#include "Coord.h"
#include "Piece.h"

using namespace std;

class Moves {
    // Generates a list of coords that is valid for the given piece
    virtual Coord *generateValidMove(const Piece *Piece) const;
    

    // Generates the coordinate for the move based on the number of steps
    // and the direction
    virtual Coord *diagnol(int steps) const;
    virtual Coord *updown(int steps) const;
    virtual Coord * leftright(int steps) const;
};
#endif
