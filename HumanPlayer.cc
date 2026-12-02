//#include <iostream>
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
/*
void HumanPlayer::extractPieces(map<Piece *, vector<Coord>> list, int startIndex)
{
    for (int i = 0; i < CONST::XSIZE; ++i)
    {
        for (int j = startIndex; j < startIndex + 2; j++)
        {
            Piece *p = board.at(i).at(j).getPiece();
            cout << "Got peice: " << p << endl;
            if (p == nullptr) continue;
            list[p] = board.at(i).at(j).getPiece()->generateValidMoves(p, board);

            cout << "Moves gereated: " << endl;
            for (int k = 0; k < list[p].size(); ++k)
            {
                cout << "\t" << list[p][k] << endl;
            }
        }
    }
    cout << "Finished extracting the pieces" << endl;
}
*/

HumanPlayer::HumanPlayer(string color, Terminal &t, Board &b) : 
                            color{color}, t{t}, b{b}, board{b.getBoard()}
{ 
    name = t.getName(); 
    //cout << "made before extraction" << endl;
    /*
    if (color == CONST::WHITE)
    {
        //cout << "Made into white extract" << endl;
        extractPieces(list, 6);
    }
    else
    {
        //cout << "made into black extract" << endl;
        extractPieces(list, 0);
    }
    //cout << "made past extraction" << endl;
    */
}

vector<Data> HumanPlayer::generateValidMoves() const
{
    const auto &board = b.getBoard();

    vector<Data> validMoves;
    
    for (int i = 0; i < int(board.size()); ++i)
    {
        for (int j = 0; j < int(board[i].size()); ++j)
        {
            if (board[i][j].getPiece() == nullptr)
                continue;

            Piece *p = board[i][j].getPiece();

            if (p->Color() != color)
                continue;

            vector<Coord> moves = p->generateValidMoves(p, board);

            for (int k = 0; k < int(moves.size()); ++k)
                validMoves.push_back(Data{Coord{i, j}, moves[k]});
        }
    }
    return validMoves;
}

Data HumanPlayer::generateMove()
{
    //cout << "Made to generate move" << endl;

    // Computes the valid moves for the player
    vector<Data> validMoves = generateValidMoves();
    
    // Prints the valid moves for the player
    t.printPlayerMoveOp(validMoves, b.getBoard());

    Data playerMove = t.getUserMove(validMoves);
    //cout << "Made past recording user move input" << endl;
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