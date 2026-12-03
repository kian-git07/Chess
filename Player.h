#ifndef PLAYER_H
#define PLAYER_H

#include <string>

#include "Coord.h"
#include "Data.h"
#include "Board.h"
#include "Terminal.h"

using namespace std;

class Player{
    public:
        virtual Data generateMove() = 0;
        // checks if the king of the specified color is under check
        bool IsCheck(Board &board, const string &color, const Data *move = nullptr);
        virtual ~Player() = default;
};

class HumanPlayer : public Player {
    string name;
    string color;
    Terminal t;
    Board &b;
    vector<vector<Tile>> &board;
    
    // Returns a vector of all the moves the player can make
    vector<Data> generateValidMoves() const;
    //map<Piece *, vector<Coord>> list;

    //void extractPieces(map<Piece *, vector<Coord>> list, int startIndex);

    public:
        HumanPlayer(string color, Terminal &t, Board &b);
        // Gets a move from the player
        virtual Data generateMove();

        string getName();
        void setName(string name);
        string getColor();
        void setColor(string color);
        //~HumanPlayer() = default;
};

class ComputerPlayer : public Player{
    int level;
    string color;
    Board &b;
    // returns a vector valid moves of all the pieces
    vector<Data> getValidMoves(Board &board, const string &color);
    // checks if there is an enemy peice at the final coord 
    // that could be captured
    bool checkIfCapture(Board &board, const Coord &coordinate);

    bool checkAvoidCapture(Board &board, const Data &move);

    Data pickRandom(const vector<Data> &moves);

    int getPieceValue(const Piece *p);

    int evaluateMove(Board &board, const Data &move);

    int getMaxPossibleLoss(Board &board, const Data &move);

    public:
        ComputerPlayer(int level, string color, Board &b);   
        Data generateMove() override;
        Data genL1(Board &board);
        Data genL2(Board &board);
        Data genL3(Board &board);
        Data genL4(Board &board);
        //~ComputerPlayer() = default;
};

#endif