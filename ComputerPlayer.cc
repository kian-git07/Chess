#include <iostream>
#include <string>
#include "Coord.h"
#include "Player.h"
#include "Tiles.h"
#include "Piece.h"
#include <vector>
#include <cstdlib>

uisng namespace std;

ComputerPlayer::ComputerPlayer(string level, string color):
level{level}, color{color} {}

//Generates a vector of all 
vector<MovePrevNext> getValidMoves(Board &board){
    auto Tile = board.getBoard();
    vector<MovePrevNext> PossibleMoves;
    for(int row=0; row<8; row++){
        for(int col=0; col<8; col++){
            tiles[row][col].getPiece()
            if(piece.getColor()!=color){ continue; }
            if(piece == nullptr){ continue; }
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

