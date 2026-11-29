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
    string symbol;

    public:
    Piece(string color, string symbool);
    // Generates and array of valid moves for the piece
    //explicit Piece(string color, string sym);
    virtual vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
    virtual bool checkValidMove(Coord coord) const;
    virtual bool movedDouble();
    string Color() const;
    string Sym() const;
    void setSym(string symbol);
};

class Pawn : public Piece {
    bool duble = false;
    public:
        Pawn(string color, string symbol);
        Coord enpassant(int xcurr, int ycurr, string opColor, vector<vector<Tile>> board) const;
        bool movedDouble() const;
        void finishedDouble();
        vector<Coord> generateValidMoves(Coord currLoc, const vector<vector<Tile>> board) const;
};

class Knight : public Piece {
    public:
        Knight(string color, string symbol);
        vector<Coord> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

class King : public Piece {
    public:
        King(string color, string symbol);
        vector<Coord> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

class Queen : public Piece {
    public:
        Queen(string color, string symbol);
        vector<Coord> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

class Rook : public Piece {
    public:
        Rook(string color, string symbol);
        vector<vector<Coord>> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

class Bishop : public Piece {
    public:
        Bishop(string color, string symbol);
        vector<vector<Coord>> genereateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const;
};

#endif