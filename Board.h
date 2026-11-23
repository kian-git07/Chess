#ifndef BOARD_H
#define BOARD_H
#include "Tile.h"
#include "Queue.h"
#include "Coord.h"

class Board {
    // a pointer to the 8x8 board
    Tile **board;

    string computeColor(int x, int y);

    public:
    explicit Board(int xsize = 8, int ysize = 8);
    ~Board();
    Board(const Board &other);
    Board(Board &&other);
    Board &operator=(const Board &other);
    Board &operator=(Board &&other);

    // Prints the given board
    void print() const;
    // Returns the board
    Tile *getBoard() const;
    // Returns true if the given move is valid, false otherwise.
    bool validMove(const Coord &move, const Piece *piece) const;
    // Returns true if the given move is in check relative to the piece, false otherwise.
    bool inCheck(const Coord &move, const Piece *piece) const;
};

std::ostream &operator<<(std::ostream &out, const Board b);
std::istream &operator>>(std::istream &in, Board &b);

#endif
