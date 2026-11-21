#ifndef PIECE_H
#define PIECE_H
#include <string>
#include "Coord.h"

using namespace std;

class Piece {
    string color;
    string type; // The piece type

    public:
    // Generates and array of valid moves for the piece
    explicit Piece(string color, string type);

    virtual Coord *generateValidMoves() const = 0;
    virtual bool checkValidMove(Coord coord, string peice) const = 0;
    string getColor() const;
    string getType() const;
};

#endif

