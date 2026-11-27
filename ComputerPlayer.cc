#include <iostream>
#include <string>
#include "Coord.h"
#include "Player.h"
#include "Tile.h"
#include "Piece.h"
#include "Board.h"
#include <vector>
#include <cstdlib>

using namespace std;

ComputerPlayer::ComputerPlayer(int level, string color) : level{level}, color{color} {}

//Generates a vector of all 
vector<MovePrevNext> getValidMoves(Board &board){
    auto b = board.getBoard();
    vector<Data> PossibleMoves;

    for(int row = 0; row < 8; ++row) 
    {
        for(int col = 0; col < 8; ++col) 
        {
            if (b.at(row).at(col).getPiece()->Color() != color) { continue; }
            if(b.at(row).at(col).getPiece() == nullptr){ continue; }
            vector<Coord> moves = piece->generateMove();
            for(int i=0; i<moves.size(); i++){
                PossibleMoves.push_back(MovePrevNext{Coord{row, col}, moves[i]});
            }
        }
    }
    return PossibleMoves;
}

MovePrevNext ComputerPlayer::genL1(Bord &board){
    vector<MovePrevNext> PossibleMoves= getValidMoves(board);
    int moveIdx = rand() % PossibleMoves.size();
    return PossibleMoves[moveidx];
}

MovePrevNext ComputerPlayer::genL2(Board &board){
    vector<MovePrevNext> PossibleMoves= getValidMoves(board);
}

