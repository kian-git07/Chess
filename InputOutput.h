#ifndef INPUTOUTPUT_H
#define INPUTOUTPUT_H

#include <string>
#include <vector>
#include <iostream>

#include "queue.h"

using namespace std;

class Board;

class InputOutput {
    protected:

        // Converts a square to a coordinate
        static Coord parseSquare(const string &square);

    public:

        virtual ~InputOutput();

        // Displays the current board
        virtual void display(const Board &board) = 0;

        // Reads moves in file order or throws if the file cannot be loaded
        static Queue readMoves(const string &fileName);

        // Writes moves in the given order and returns whether the file was saved 
        static bool writeMoves(const string &fileName, const vector<Data> &moves);
};

#endif
