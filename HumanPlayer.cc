//#include <iostream>
#include <string>
#include <vector>

#include "Board.h"
#include "terminal.h"
#include "Coord.h"
#include "Player.h"
#include "Tile.h"

HumanPlayer::HumanPlayer(string color, Terminal &t, Board &b) : 
                            color{color}, t{t}, b{b}, board{b.getBoard()} { name = t.getName(); }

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

    // Computes the valid moves for the player
    vector<Data> validMoves = generateValidMoves();
    
    // Prints the valid moves for the player
    t.printPlayerMoveOp(validMoves, b.getBoard());

    Data playerMove = t.getUserMove(validMoves);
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