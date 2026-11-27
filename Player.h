#ifndef PLAYER_H
#define PLAYER_H
#include <iostream>
#include <string>
#include "Coord.h"
#include "data.h"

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
    public:
        ComputerPlayer(int level, string color);
        virtual Data generateMove();
        Data genL1(Board &board);
        Data genL2(Board &board);
        Data genL3(Board &board);
        ~ComputerPlayer();
};

#endif