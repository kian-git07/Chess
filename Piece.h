#ifndef PIECE_H
#define PIECE_H

#include <array>
#include <initializer_list>
#include <string>
#include <vector>

#include "Coord.h"
#include "data.h"

using namespace std;

class Data;
class Tile;

class Piece {
    string color;
    string id;
    string symbol;
    bool moved = false;

    protected:
    using Position = vector<vector<const Piece *>>;

    static Position getPosition(const vector<vector<Tile>> &board);
    static bool onBoard(Coord square, const Position &position);
    static bool clearPath(Coord from, Coord to, const Position &position);
    static bool isAttacked(Coord square, const string &color, const Position &position);
    static vector<Coord> movesInDirections(const Piece *piece, const vector<vector<Tile>> &board,
                                            initializer_list<array<int, 2>> directions, bool sliding);

    public:
    // Generates and array of valid moves for the piece
    explicit Piece(string color, string type);
    virtual vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const = 0;
    bool checkValidMove(Coord coord, const vector<vector<Tile>> &board) const;
    virtual bool movedDouble() const;
    bool hasMoved() const;
    void markMoved();
    string Color() const;
    string Sym() const;
    string Id() const;
    void setSym(string symbol);
    static bool checkSquareAttacked(Coord square, const string &color, const vector<vector<Tile>> &board, const Data *move = nullptr);
    virtual ~Piece();
};

class Pawn : public Piece {
    bool duble = false;
    public:
        explicit Pawn(string color, string symbol);
        ~Pawn();
        Coord enpassant(int xcurr, int ycurr, string opColor, vector<vector<Tile>> board) const;
        bool movedDouble() const override;
        void finishedDouble();
        vector<Coord> generateValidMoves(Coord currLoc, const vector<vector<Tile>> board) const;
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const override;
};

class Knight : public Piece {
    public:
        explicit Knight(string color);
        ~Knight();
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const override;
};

class King : public Piece {
    public:
        explicit King(string color);
        ~King();
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const override;
};

class Queen : public Piece {
    public:
        explicit Queen(string color);
        ~Queen();
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const override;
};

class Rook : public Piece {
    public:
        explicit Rook(string color);
        ~Rook();
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const override;
};

class Bishop : public Piece {
    public:
        explicit Bishop(string color);
        ~Bishop();
        vector<Coord> generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const override;
};

#endif
