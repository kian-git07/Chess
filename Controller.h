#ifndef CONTROLLER_H
#include "Coord.h"
#include "Piece.h"

class Controller {
    // Returns true if the given move is valid, false otherwise.
    bool validMove(const Coord &move, const Piece *piece) const;
    // Returns true if the given move is in check relative to the piece, false otherwise.
    bool inCheck(const Coord &move, const Piece *piece) const;
};

#endif