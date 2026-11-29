#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "Tile.h"
#include "Constants.h"
#include "Board.h"
#include "Player.h"
#include "terminal.h"
#include <string>
#include <iostream>
#include <vector>

using namespace std;

class Controller
{
    string mode;
    Board board;
    ostream &out;
    istream &in;

    public:
    Controller(int xsize = CONST::XSIZE, int ysize = CONST::YSIZE, ostream &out = cout, istream &in = cin);
    void start(Player *p1, Player *p2);
    bool gameOver(const vector<vector<Tile>> board) const;
    void printBoard() const;
    void setUp();
};

#endif