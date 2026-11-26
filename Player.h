#ifndef PLAYER_H
#define PLAYER_H
#include <iostream>
#include <string>
#include "Coord.h"

class Player{
    public:
        virtual coord generateMove() = 0;
}

class HumanPlayer : public Player{
    string name;
    string color;
    public:
        HumanPlayer(string name, string color);
        virtual Coord generateMove();
        string getName();
        void setName(string name);
        string getColor();
        void setColor(string color);
        ~HumanPlayer();
}

class ComputerPlayer : public Player{
    int level;
    string color;
    public:
        ComputerPlayer(string level, string color);
        virtual coord generateMove();
        MovePrevNxt genL1(Board &board);
        MovePrevNxt genL2(Board &board);
        MovePrevNxt genL3(Board &board);
        ~ComputerPlayer();
}