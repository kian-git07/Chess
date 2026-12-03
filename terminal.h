#ifndef TERMINAL_H
#define TERMINAL_H

#include <string>
#include <iostream>

#include "InputOutput.h"
#include "Piece.h"
#include "Coord.h"

using namespace std;

class Terminal : public InputOutput {
    float whiteHalfPoints = 0;
    float blackHalfPoints = 0;

    // Awards one point to the given player
    void awardWin(const string &winner);

    bool invalidMove(const Data move, const vector<Data> validMoves) const;

    public:
        Terminal(ostream &out, istream &in);

        // Displays the current board in the terminal
        void display(const Board &board) override;

        // Displays rank indexed pieces, with rank 1 at index 0 and file a at index
        // 0
        void display(const char pieces[8][8]) const;

        // Reads one coordinate from the terminal
        Coord getMove();

        // Announces which player's king is in check
        void showCheck(const string &color) const;

        // Announces the winner and awards a point for checkmate
        void showCheckmate(const string &winner);

        // Announces stalemate and awards half a point to each player
        void showStalemate();

        void showDraw();

        // Announces and awards a point to the player who did not resign
        void showResignation(const string &resigned);

        // Prints the accumulated score for both players
        void showFinalScore() const;

        string getName() const;

        void printPlayerMoveOp(const vector<Data> validMoves,
                                const vector<vector<Tile>> &board) const;
        void showModes() const;

        Data getUserMove(const vector<Data> validMoves) const;

        static Data extractMove(const string input);

        ostream &getOut();
        istream &getIn();
};

#endif