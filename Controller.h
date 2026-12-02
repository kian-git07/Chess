#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "Tile.h"
#include "Constants.h"
#include "Board.h"
#include "Player.h"
#include <string>
#include <iostream>
#include <vector>

using namespace std;

class Controller
{
    string mode;
    Board &b;
    ostream &out;
    istream &in;

    void setPiece(const string type, const string color);

  public:
    Controller(Board &b, ostream &out = cout, istream &in = cin);
    void start(Player *p1, Player *p2);
    bool gameOver(Board &board, Player *p1, Player *p2) const;
    void setUp();
    bool stalemate(Board &b, string color);
};

#endif