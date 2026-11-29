#ifndef PIECE_H
#define PIECE_H
#include <string>
#include <vector>
#include <map>
#include "Coord.h"

using namespace std;

class Tile;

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
        explicit Knight(string color);
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const override;
        bool checkValidMove(Coord coord) const override;
};

class King : public Piece {
    public:
        explicit King(string color);
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const override;
        bool checkValidMove(Coord coord) const override;
};

class Queen : public Piece {
    public:
        explicit Queen(string color);
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const override;
        bool checkValidMove(Coord coord) const override;
};

class Rook : public Piece {
    public:
        explicit Rook(string color);
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const override;
        bool checkValidMove(Coord coord) const override;
};

class Bishop : public Piece {
    public:
        explicit Bishop(string color);
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> board) const override;
        bool checkValidMove(Coord coord) const override;
};

#endif
