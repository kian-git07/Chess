#ifndef BOARD_H
#define BOARD_H

#include <vector>

#include "Tile.h"
#include "Queue.h"
#include "Coord.h"

class Board {
    // a pointer to the 8x8 board
    vector<vector<Tile>> board;
    int xsize;
    int ysize;

    // Computes the color given an index
    string computeColor(int x, int y);

    public:
        explicit Board(int xsize = 8, int ysize = 8);

        // Sets all the pieces in their standard positions
        void setPieces();
        // Sets an empty board;
        void setEmpty();

        // Makes a move based on pos
        void move(const Data pos);

        // Prints the given board
        string print() const;

        // Returns the board
        vector<vector<Tile>> &getBoard();

        int getXsize() const;
        int getYsize() const;
};

std::ostream &operator<<(std::ostream &out, const Board b);
//std::istream &operator>>(std::istream &in, Board &b);

#endif
