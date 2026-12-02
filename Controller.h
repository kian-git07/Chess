#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <string>
#include <iostream>

#include "Tile.h"
#include "Board.h"
#include "Player.h"

using namespace std;

class Controller
{
    string mode;
    Board &b;
    ostream &out;
    istream &in;

    bool gameOver(Board &board, Player *p1, Player *p2) const;
    bool stalemate(Board &b, string color);

    public:
        Controller(Board &b, ostream &out = cout, istream &in = cin);
        void start(Player *p1, Player *p2);
};

#endif