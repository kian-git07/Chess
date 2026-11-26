#include <iostream>
#include <string>
#include "Coord.h"
#include "Player.h"

HumanPlayer::HumanPlayer(string name, string color): 
name{name}, color{color} {}

Coord HumanPlayer::generateMove(){
    string from;
    string to;
    cin << from << to;
    return Coord{from, to};
}

string HumanPlayer::getName(){
    return name;
}

void HumanPlayer::setName(string name){
    this->name = name;
}

string HumanPlayer::getColor(){
    return color;
}

void HumanPlayer::setColor(string color){
    this->color = color;
}

HumanPlayer::~HumanPlayer(){}
