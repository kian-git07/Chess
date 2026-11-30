#ifndef PLAYER_H
#define PLAYER_H
#include <iostream>
#include <string>
#include <map>
#include "queue.h"
#include "Coord.h"
#include "data.h"
#include "Board.h"
#include "terminal.h"

using namespace std;

class Player{
    public:
        virtual Data generateMove() = 0;
};

class HumanPlayer : public Player{
    string name;
    string color;
    Terminal t;
    Board &b;
    vector<vector<Tile>> board;

    map<Piece *, vector<Coord>> list;
    int adjmap[CONST::XSIZE][CONST::YSIZE];

    void extractPieces(map<Piece *, vector<Coord>> list, int startIndex);

    public:
        HumanPlayer(string color, Terminal t, Board &b);
        virtual Data generateMove();
        string getName();
        void setName(string name);
        string getColor();
        void setColor(string color);
};

class ComputerPlayer : public Player{
    int level;
    string color;
    // returns a vector valid moves of all the pieces
    vector<Data> getValidMoves(Board &board);
    // checks if there is an enemy peice at the final coord 
    // that could be captured
    bool checkIfCapture(Board &board, Coord &coordinate);
    // checks if the king of the specified color is under check
    bool IsCheck(Board &board, string color);
    public:
        ComputerPlayer(int level, string color);   
        virtual Data generateMove();
        Data genL1(Board &board);
        Data genL2(Board &board);
        Data genL3(Board &board);
        ~ComputerPlayer();
};

#endif