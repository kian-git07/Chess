#include <iostream>
#include <string>
#include "Coord.h"
#include "Player.h"
#include "Tile.h"
#include "Piece.h"
#include "data.h"
#include <vector>
#include <cstdlib>

using namespace std;

ComputerPlayer::ComputerPlayer(int level, string color) : level{level}, color{color} {}

//Generates a vector of all 
vector<Data> ComputerPlayer::getValidMoves(Board &board){
    auto &Tile = board.getBoard();
    vector<Data> PossibleMoves;
    for(int row = 0; row < 8; row++){
        for(int col = 0; col < 8; col++){
            Piece *p = Tile[row][col].getPiece();
            if(p == nullptr){ continue; }
            if(p->Color() != color){ continue; }
            if(p == nullptr){ continue; }
            vector<Coord> moves = p->generateValidMoves(p, Tile);
            for(int i=0; i<moves.size(); i++){
                PossibleMoves.push_back(Data{Coord{row, col}, moves[i]});
            }
        }
    }
    return PossibleMoves;
}

bool ComputerPlayer::checkIfCapture(Board &board, Coord &coordinate){
    auto &Tile = board.getBoard();
    bool flag = false;
    Piece *p = Tile[coordinate.getX()][coordinate.getY()].getPiece();
    if(p == nullptr){ return flag; }
    if(p->Color() = color){ return flag; }
    flag = true;
    return flag;
}

Data ComputerPlayer::genL1(Board &board){
    vector<Data> PossibleMoves= getValidMoves(board);
    int moveIdx = rand() % PossibleMoves.size();
    return PossibleMoves[moveIdx];
}

Data ComputerPlayer::genL2(Board &board){
    vector<Data> PossibleMoves = getValidMoves(board);
    vector<Data> preferredMoves;
    for(int i = 0; i < PossibleMoves.size(); i++){
        if(checkIfCapture(board, PossibleMoves[i].getTo())){
            preferredMoves.push_back(PossibleMoves[i]);
        }
    }
    if(preferredMoves.size() != 0){
        int moveIdx = rand() % preferredMoves.size();
        return preferredMoves[moveIdx];
    }
    return PossibleMoves[rand() % PossibleMoves.size()];

}

Data ComputerPlayer::genL3(Board &board){
    
}

