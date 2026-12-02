#include <sstream>
#include <iostream>
#include <cstdlib>
#include <memory>
#include "Controller.h"
#include "Board.h"
#include "Player.h"
#include "terminal.h"
#include "data.h"
#include "history.h"
#include "InputOutput.h"

using namespace std;

Controller::Controller(Board &b, ostream &out, istream &in) : b{b}, out{out}, in{in}
{}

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


void Controller::start(Player *p1, Player *p2)
{
    Terminal t{out, in};
    History history;

    bool alternator = true;
    //bool gameFinished = false;

    string command = "";
    out << "The game has started!" << endl;
    while (true)
    {
        out << b;
        out << "Enter command: ";

        if (gameOver(b, p1, p2))
        {
            if (findKing(b.getBoard(), CONST::W_KING) == nullptr || findKing(b.getBoard(), CONST::B_KING) == nullptr)
            {
                t.showDraw();
                t.showFinalScore();
                b.setPieces();
                continue;
            }
            const string playerColor = alternator ? "White" : "Black";
            t.showCheckmate(playerColor);
            t.showFinalScore();
            //gameFinished = true;
            b.setPieces();
            continue;
        }
        //cout << "Made past gameOver check" << endl;
        if (stalemate(b, alternator ? CONST::BLACK : CONST::WHITE))
        {
            t.showStalemate();
            t.showFinalScore();
            b.setPieces();
            //gameFinished = true;
            continue;
        }


        if (!(in >> command)) break;

        /*
        if (gameFinished && (command == "m" || command == "resign"))
        {
            out << "The game has ended." << endl;
            continue;
        }
        */

        if (command == "resign")
        {
            t.showResignation(alternator ? "White" : "Black");
            t.showFinalScore();
            b.setPieces();
            //gameFinished = true;
            continue;
        }
        else if (command == "quit") break;

        else if (command == "history")
        {
            const auto moves = history.movesNewestFirst();
            if (moves.empty()) out << "No moves recorded." << endl;
            for (const Data &move : moves) out << move << '\n';
            continue;
        }

        else if (command == "save")
        {
            string fileName;
            if (history.writeNextGame(fileName)) out << "Game saved to " << fileName << '.' << endl;
            else out << "Could not save game." << endl;
            continue;
        }

        else if (command == "load")
        {
            string fileName;
            if (!(in >> fileName)) break;
            try
            {
                const Queue moves = InputOutput::readMoves(fileName);
                for (const Data &move : moves) out << move << '\n';
            }
            catch (const char *message)
            {
                out << message << endl;
            }
            continue;
        }

        else if (command == "m")
        {
            //cout << "Read m command" << endl;

            //cout << "p1: " << p1 << endl;
            //cout << "p2: " << p2 << endl;
            Data move = alternator ? p1->generateMove() : p2->generateMove();
            //cout << "Move: " << move.getFrom() << move.getTo() << endl;
            b.move(move); // Make the move on the board

            const string playerColor = alternator ? "White" : "Black";
            history.recordMove(move, playerColor);

            if (alternator ? p2->IsCheck(b, CONST::BLACK) : p1->IsCheck(b, CONST::WHITE))
            {
                //cout << "made into check functions" << endl;
                t.showCheck(alternator ? "Black" : "White");
                //cout << "Made past show check" << endl;
            }
            //cout << "Made past check check" << endl;

            if (gameOver(b, p1, p2))
            {
                t.showCheckmate(playerColor);
                t.showFinalScore();
                //gameFinished = true;
                b.setPieces();
                break;
            }
            //cout << "Made past gameOver check" << endl;
            if (stalemate(b, alternator ? CONST::BLACK : CONST::WHITE))
            {
                t.showStalemate();
                t.showFinalScore();
                b.setPieces();
                //gameFinished = true;
                continue;
            }

            //cout << "Made past Stalemate check" << endl;
            alternator = !alternator;
        }

        else if (command == "set")
        {
            b.setEmpty();

            string type = "";
            string move;
            string color;
            auto &board = b.getBoard();

            while (true)
            {
                out << "What piece do you want to place: ";
                in >> type;

                if (type == "exit")
                {
                    out << "Exiting piece setter" << endl;
                    break;
                }

                out << "Enter coordinate to place piece: ";
                in >> move;
                if (move == "exit")
                    break;

                Coord coord = Coord::compCoord(move);
                if (type == CONST::B_BISHOP)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Bishop{CONST::BLACK});
                else if (type == CONST::B_KNIGHT)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Knight{CONST::BLACK});
                else if (type == CONST::B_PAWN)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Pawn{CONST::BLACK, CONST::B_PAWN});
                else if (type == CONST::B_KING)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new King{CONST::BLACK});
                else if (type == CONST::B_QUEEN)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Queen{CONST::BLACK});
                else if (type == CONST::B_ROOK)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Rook{CONST::BLACK});

                else if (type == CONST::W_BISHOP)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Bishop{CONST::WHITE});
                else if (type == CONST::W_KNIGHT)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Knight{CONST::WHITE});
                else if (type == CONST::W_PAWN)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Pawn{CONST::WHITE, CONST::W_PAWN});
                else if (type == CONST::W_KING)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new King{CONST::WHITE});
                else if (type == CONST::W_QUEEN)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Queen{CONST::WHITE});
                else if (type == CONST::W_ROOK)
                    board.at(coord.getX()).at(coord.getY()).setPiece(new Rook{CONST::WHITE});
                out << b;
            }
        }

        else {
            out << "The provided command is invalid." << endl;
            out << "Please try again";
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

bool Controller::gameOver(Board &board, Player *p1, Player *p2) const
{
    auto &b = board.getBoard();
    Piece *whiteKing = findKing(b, CONST::W_KING);
    Piece *blackKing = findKing(b, CONST::B_KING);

    if (whiteKing == nullptr || blackKing == nullptr)
    {
        return true;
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