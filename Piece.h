#ifndef PIECE_H
#define PIECE_H
#include <string>
#include <vector>
#include <map>
#include "Coord.h"
#include "Tile.h"

using namespace std;

class Piece {
    string color;
    string id; // The piece type
    string symbol;

    public:
    // Generates and array of valid moves for the piece
    explicit Piece(string color, string type);

    // Returns a 2-D array that has 
    // 0 => Empty square
    // 1 => square is now attacked (This is what is generated/calculated)
    // -1 => square is already occupied by a piece that is friendly
    // -2 => square is already occupied by a piece that is enemy
    virtual vector<vector<Coord>> generateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const = 0;
    virtual bool checkValidMove(Coord coord) const = 0;
    string getColor() const;
    string getId() const;
    string getSym() const;
    void setSym(string symbol);
};

class Pawn : public Piece {
    public:
        map<Piece *, vector<Coord>> Pawn::generateValidMoves(const vector<vector<Tile>> board) const;
};

class Knight : public Piece {
    public:
        vector<vector<Coord>> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

class King : public Piece {
    public:
        vector<vector<Coord>> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

class Queen : public Piece {
    public:
        vector<vector<Coord>> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

class Rook : public Piece {
    public:
        vector<vector<Coord>> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

class Bishop : public Piece {
    public:
        vector<vector<Coord>> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

#endif
