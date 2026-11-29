#include <iostream>
#include <string>
#include <vector>
#include "Board.h"
#include "terminal.h"
#include "Constants.h"
#include "Coord.h"
#include "Player.h"
#include "Tile.h"

// This function should ONLY be called once at the beginning of the game to set up the 
// Graphs
void HumanPlayer::extractPieces(map<Piece *, vector<Coord>> list, int startIndex)
{
    for (int i = startIndex; i < startIndex + 2; ++i)
    {
        for (int j = 0; j < CONST::YSIZE; j++)
        {
            Piece *p = board.at(i).at(j).getPiece();
            list[p] = board.at(i).at(j).getPiece()->generateValidMoves(p, board);
        }
    }
}

HumanPlayer::HumanPlayer(string color, Terminal t, Board &b) : 
                            color{color}, t{t}, b{b}, board{b.getBoard()}
{ 
    name = t.getName(); 
    if (color == CONST::WHITE)
        extractPieces(list, 6);
    else
        extractPieces(list, 0);
    
    for (int i = 0; i < CONST::XSIZE; ++i)
        for (int j = 0; j < CONST::YSIZE; ++j)
            adjmap[i][j] = 0;
}

Data HumanPlayer::generateMove()
{
    t.printPlayerMoveOp(list);
    Data playerMove = t.getUserMove(list);
    return playerMove;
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