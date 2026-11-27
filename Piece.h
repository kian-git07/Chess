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
    virtual vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const = 0;
    virtual bool checkValidMove(Coord coord) const = 0;
    virtual bool movedDouble();
    string Color() const;
    string Id() const;
    string Sym() const;
    void setSym(string symbol);
};

class Pawn : public Piece {
    bool duble = false;
    public:
        Coord enpassant(int xcurr, int ycurr, string opColor, vector<vector<Tile>> board) const;
        bool movedDouble() const;
        void finishedDouble();
        vector<Coord> generateValidMoves(Coord currLoc, const vector<vector<Tile>> board) const;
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
