#include <sstream>
#include <iostream>
#include <cstdlib>
#include <memory>
#include "Controller.h"
#include "Board.h"
#include "Player.h"
#include "terminal.h"
#include "data.h"

using namespace std;

Controller::Controller(int xsize, int ysize, ostream &out, istream &in) : board{Board(xsize, ysize)}, out{out}, in{in}
{}

void Controller::start(Player *p1, Player *p2)
{
    Terminal t{cout, cin};
    Board b;
    auto &board = b.getBoard();

    bool alternator = false;

    Data move = p1->generateMove();
    while (true)
    {
        b.move(move); // Make the move on the board

        move = p2->generateMove();
        if (gameOver(board))
            break;

        move = alternator ? p1->generateMove() : p2->generateMove();
        alternator = !alternator;
    }
}

bool Controller::gameOver(const vector<vector<Tile>> board) const
{

}

void Controller::setUp()
{

}