#ifndef PLAYER_H
#define PLAYER_H
#include <iostream>
#include <string>
#include "queue.h"
#include "Coord.h"
#include "data.h"
#include "Board.h"

class Player{
    public:
        virtual Data generateMove() = 0;
};

class HumanPlayer : public Player{
    string name;
    string color;
    public:
        HumanPlayer(string name, string color);
        virtual Data generateMove();
        string getName();
        void setName(string name);
        string getColor();
        void setColor(string color);
        ~HumanPlayer();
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