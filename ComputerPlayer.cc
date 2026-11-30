#include <iostream>
#include <string>
#include "Coord.h"
#include "Player.h"
#include "Tile.h"
#include "Piece.h"
#include "data.h"
#include <vector>
#include <cstdlib>
#include "Constants.h"

using namespace std;

ComputerPlayer::ComputerPlayer(int level, string color, Board &b) : level{level}, color{color}, b{b} {}

//Generates a vector of all 
vector<Data> ComputerPlayer::getValidMoves(Board &board, const string &color){
    auto &Tile = board.getBoard();
    vector<Data> PossibleMoves;
    for(int row = 0; row < Tile.size(); row++){
        for(int col = 0; col < Tile[col].size(); col++){
            Piece *p = Tile[row][col].getPiece();
            
            if(p == nullptr){ continue; }
            if(p->Color() != color){ continue; }
            
            vector<Coord> moves = p->generateValidMoves(p, Tile);
            for(int i=0; i<moves.size(); i++){
                PossibleMoves.push_back(Data{Coord{row, col}, moves[i]});
            }
        }
    }
    return PossibleMoves;
}

bool ComputerPlayer::checkIfCapture(Board &board, const Coord &coordinate){
    auto &Tile = board.getBoard();
    Piece *p = Tile[coordinate.getX()][coordinate.getY()].getPiece();
    if(p == nullptr){ return false; }
    if(p->Color() == color){ return false; }
    return true;
}

bool ComputerPlayer::checkAvoidCapture(Board &board, const Data &move){
    auto &Tile = board.getBoard();
    bool currThreat = Piece::checkSquareAttacked(move.getFrom(), color, Tile);
    bool moveThreat = Piece::checkSquareAttacked(move.getTo(), color, Tile, &move);
    return currThreat && !moveThreat;
}

bool ComputerPlayer::IsCheck(Board &board, string &color, const Data *move){
    auto &Tile = board.getBoard();
    string kingSym = (color == CONST::WHITE) ? CONST::W_KING : CONST::B_KING;
    for(int i = 0; i < Tile.size(); i++){
        for(int j = 0; j < Tile[i].size(); j++){
            Piece *p = Tile[i][j].getPiece();
            if(p == nullptr){ continue; }

            if(p->Sym() == kingSym){
                Coord kingPos{i, j};
                if(move != nullptr && !(kingPos != move->getFrom())){
                    kingPos = move->getTo();
                }
                return Piece::checkSquareAttacked(kingPos, color, Tile, move);
            }
        }
    }
    return false;
}

Data ComputerPlayer::pickRandom(const vector<Data> &moves){
    if(moves.empty()){
        throw "No valid Moves";
    }
    int moveIdx = rand() % moves.size();
    return moves[moveIdx];
}


Data ComputerPlayer::genL1(Board &board){
    vector<Data> PossibleMoves= getValidMoves(board, color);
    return pickRandom(PossibleMoves);
}

Data ComputerPlayer::genL2(Board &board){
    vector<Data> PossibleMoves = getValidMoves(board, color);
    vector<Data> preferredMoves;
    string oppColor = (color == CONST::WHITE) ? CONST::BLACK : CONST::WHITE;    
    for(int i = 0; i < PossibleMoves.size(); i++){
        if(checkIfCapture(board, PossibleMoves[i].getTo()) || IsCheck(board, oppColor, &PossibleMoves[i])){
            preferredMoves.push_back(PossibleMoves[i]);
        }
    }
    if(!(preferredMoves.empty())){
        return pickRandom(preferredMoves);
    }
    return pickRandom(PossibleMoves);
}

Data ComputerPlayer::genL3(Board &board){
    vector<Data> PossibleMoves = getValidMoves(board, color);
    vector<Data> preferredMoves;
    string oppColor = (color == CONST::WHITE) ? CONST::BLACK : CONST::WHITE;
    for(int i = 0; i < PossibleMoves.size(); i++){
        if(checkIfCapture(board, PossibleMoves[i].getTo()) || IsCheck(board, oppColor, &PossibleMoves[i]) || checkAvoidCapture(board, PossibleMoves[i])){
            preferredMoves.push_back(PossibleMoves[i]);
        }
    }
    if(!(preferredMoves.empty())){
        return pickRandom(preferredMoves);
    }
    return pickRandom(PossibleMoves);
}

Data ComputerPlayer::generateMove(){
    if(level == 1){
        return genL1(b);
    }
    else if(level ==2){
        return genL2(b);
    }
    else if(level == 3){
        return genL3(b);
    }
    else{
        throw "Invalid Level";
    }
}

