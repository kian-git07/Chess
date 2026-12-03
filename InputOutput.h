#ifndef INPUTOUTPUT_H
#define INPUTOUTPUT_H

#include <string>
#include <vector>

#include "Queue.h"
#include "Tile.h"

using namespace std;

class Board;

class InputOutput {
    protected:
        ostream &out;
        istream &in;
        // Converts a square to a coordinate
        static Coord parseSquare(const string &square);

    public:
        InputOutput(ostream &out, istream &in);
        virtual ~InputOutput();

        // Displays the current board
        virtual void display(const Board &board) = 0;

        // Reads moves in file order or throws if the file cannot be loaded
        static Queue readMoves(const string &fileName);

        // Writes moves in the given order and returns whether the file was saved 
        static bool writeMoves(const string &fileName, const vector<Data> &moves);

        virtual Coord getMove() = 0;

        // Announces which player's king is in check
        virtual void showCheck(const string &color) const = 0;

        // Announces the winner and awards a point for checkmate
        virtual void showCheckmate(const string &winner) = 0;

        // Announces stalemate and awards half a point to each player
        virtual void showStalemate() = 0;

        virtual void showDraw() = 0;

        // Announces and awards a point to the player who did not resign
        virtual void showResignation(const string &resigned) = 0;

        // Prints the accumulated score for both players
        virtual void showFinalScore() const = 0;

        virtual string getName() const = 0;

        virtual void printPlayerMoveOp(const vector<Data> validMoves,
                                const vector<vector<Tile>> &board) const = 0;
        virtual void showModes() const = 0;

        virtual Data getUserMove(const vector<Data> validMoves) const = 0;

        virtual ostream &getOut() = 0;
        virtual istream &getIn() = 0;
};

#endif
