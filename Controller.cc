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

Controller::Controller(Board &b, ostream &out, istream &in) : b{b}, out{out}, in{in}
{}

void Controller::start(Player *p1, Player *p2)
{
    Terminal t{cout, cin};

    bool alternator = true;

    string command = "";
    out << "The game has started!" << endl;
    while (true)
    {
        out << b;
        out << "Enter command: ";

        in >> command;

        if (command == "resign")
        {
            t.showResignation(alternator ? CONST::WHITE : CONST::BLACK);
            t.showFinalScore();
            break;
        }

        if (command == "quit") break;

        if (command == "m")
        {
            cout << "Read m command" << endl;

            cout << "p1: " << p1 << endl;
            cout << "p2: " << p2 << endl;
            Data move = alternator ? p1->generateMove() : p2->generateMove();
            //cout << "Move: " << move.getFrom() << move.getTo() << endl;
            b.move(move); // Make the move on the board
            //cout << "Made past move" << endl;
            string color = alternator ? CONST::WHITE : CONST::BLACK;

            if (alternator ? p2->IsCheck(b, CONST::BLACK) : p1->IsCheck(b, CONST::WHITE))
            {
                //cout << "made into check functions" << endl;
                t.showCheck(alternator ? CONST::BLACK : CONST::WHITE);
                //cout << "Made past show check" << endl;
            }
            //cout << "Made past check check" << endl;

            if (gameOver(b, p1, p2))
            {
                t.showCheckmate(alternator ? CONST::WHITE : CONST::BLACK);
                t.showFinalScore();
                break;
            }
            //cout << "Made past gameOver check" << endl;
            if (stalemate(b, alternator ? CONST::BLACK : CONST::WHITE))
            {
                t.showStalemate();
                t.showFinalScore();
            }

            //cout << "Made past Stalemate check" << endl;
            alternator = !alternator;
        }
   }
}

bool Controller::stalemate(Board &b, string color)
{
    auto &board = b.getBoard();
    for (int i = 0; i < int(board.size()); ++i)
        for (int j = 0; j < int(board.at(i).size()); ++j)
        {
            Piece *p = board.at(i).at(j).getPiece();
            if (p == nullptr || p->Color() != color) continue;
            if (!p->generateValidMoves(p, board).empty()) return false;
        }
    return true;
}

Piece *findKing(const vector<vector<Tile>> board, string kingSym)
{
    for (int i = 0; i < int(board.size()); ++i)
        for (int j = 0; j < int(board[i].size()); ++j)
            {
                const Piece *p = board.at(i).at(j).getPiece();
                if (p == nullptr) continue;
                if (p->Sym() == kingSym)
                    return board.at(i).at(j).getPiece();
            }
    return nullptr;
}

bool Controller::gameOver(Board &board, Player *p1, Player *p2) const
{
    auto &b = board.getBoard();
    Piece *whiteKing = findKing(b, CONST::W_KING);
    Piece *blackKing = findKing(b, CONST::B_KING);

    if (whiteKing == nullptr || blackKing == nullptr)
    {
        throw "The king was not found";
    }

    if (whiteKing->generateValidMoves(whiteKing, b).empty() && p1->IsCheck(board, CONST::WHITE))
        return true;
    if (blackKing->generateValidMoves(blackKing, b).empty() && p1->IsCheck(board, CONST::BLACK))
        return true;
    return false;
}

void Controller::setUp()
{

}