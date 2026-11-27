#ifndef PIECE_H
#define PIECE_H
#include <string>
#include <vector>
#include "Coord.h"
#include "Tile.h"

using namespace std;

class Piece {
    string color;
    string type; // The piece type
    string symbol;
    Coord coord;

    public:
    // Generates and array of valid moves for the piece
    explicit Piece(string color, string type, Coord coord);

    // Returns a 2-D array that has 
    // 0 => Empty square
    // 1 => square is now attacked (This is what is generated/calculated)
    // -1 => square is already occupied by a piece that is friendly
    // -2 => square is already occupied by a piece that is enemy
    virtual int **generateValidMoves(const Piece *piece, const vector<vector<Tile>> board, int xsize, int ysize) const = 0;
    virtual bool checkValidMove(Coord coord) const = 0;
    string getColor() const;
    string getType() const;
    string getSym() const;
    void setSym(string symbol);
};

#endif
