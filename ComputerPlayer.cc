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
    for(int row = 0; row < int(Tile.size()); row++){
        for(int col = 0; col < int(Tile[row].size()); col++){
            Piece *p = Tile[row][col].getPiece();
            
            if(p == nullptr){ continue; }
            if(p->Color() != color){ continue; }
            
            vector<Coord> moves = p->generateValidMoves(p, Tile);
            for(int i=0; i< int(moves.size()); i++){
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


Data ComputerPlayer::pickRandom(const vector<Data> &moves){
    if(moves.empty()){
        throw "No valid Moves";
    }
    int moveIdx = rand() % moves.size();
    return moves[moveIdx];
}

int ComputerPlayer::getPieceValue(const Piece *p){
    if(p == nullptr){ return 0; }

    string symbol = p->Sym();
    if(symbol == CONST::B_PAWN || symbol == CONST::W_PAWN){
        return 1;
    }
    else if(symbol == CONST::B_KNIGHT || symbol == CONST::W_KNIGHT){
        return 3;
    }
    else if(symbol == CONST::B_BISHOP || symbol == CONST::W_BISHOP){
        return 5;
    }
    else if(symbol == CONST::B_ROOK || symbol == CONST::W_ROOK){
        return 7;
    }
    else if(symbol == CONST::B_QUEEN || symbol == CONST::W_QUEEN){
        return 9;
    }
    return 0;
}

int ComputerPlayer::getMaxPossibleLoss(Board &board, const Data &move){
    auto &Tile = board.getBoard();
    int maxLoss = 0;

    for(int i = 0; i < int(Tile.size()); i++){
        for(int j = 0; j<int(Tile[i].size()); j++){

            Piece *p = Tile[i][j].getPiece();

            if(p == nullptr){ continue; }
            if(p->Color() != color){ continue; }
            
            Coord Pos{i, j};

            //we check if position is teh initial position of the piece
            // if it is then we change the position to teh updated position 
            // in order to stimulate the move
            if(Pos == move.getFrom()){
                Pos = move.getTo();
            }
            if(Piece::checkSquareAttacked(Pos, color, Tile, &move)){
                int pieceLoss = getPieceValue(p);
                if(pieceLoss > maxLoss){
                    maxLoss = pieceLoss;
                }
            }

        }
    }
    return maxLoss;
}

int ComputerPlayer::evaluateMove(Board &board, const Data &move){
    auto &Tile = board.getBoard();

    Coord from = move.getFrom();
    Coord to = move.getTo();

    Piece *movingPiece = Tile[from.getX()][from.getY()].getPiece();
    Piece *projCapturedPiece = Tile[to.getX()][to.getY()].getPiece();

    string oppColor = (color == CONST::WHITE) ? CONST::BLACK : CONST::WHITE; 

    int pointsGained = getPieceValue(projCapturedPiece);
    int pointsLost = getMaxPossibleLoss(board, move);

    int points = (pointsGained - pointsLost) * 10;

    if(IsCheck(board, oppColor, &move)){ points += 5; }

    return points;
}


Data ComputerPlayer::genL1(Board &board){
    vector<Data> PossibleMoves= getValidMoves(board, color);
    return pickRandom(PossibleMoves);
}

Data ComputerPlayer::genL2(Board &board){
    vector<Data> PossibleMoves = getValidMoves(board, color);
    vector<Data> preferredMoves;
    string oppColor = (color == CONST::WHITE) ? CONST::BLACK : CONST::WHITE;    
    for(int i = 0; i < int(PossibleMoves.size()); i++){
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
    for(int i = 0; i < int(PossibleMoves.size()); i++){
        if(checkIfCapture(board, PossibleMoves[i].getTo()) || IsCheck(board, oppColor, &PossibleMoves[i]) || checkAvoidCapture(board, PossibleMoves[i])){
            preferredMoves.push_back(PossibleMoves[i]);
        }
    }
    if(!(preferredMoves.empty())){
        return pickRandom(preferredMoves);
    }
    return pickRandom(PossibleMoves);
}

Data ComputerPlayer::genL4(Board &board){
    vector<Data> PossibleMoves = getValidMoves(board, color);
    vector<Data> PrefferedMoves;
    auto bestScore = -10000;
    for(int i = 0; i < int(PossibleMoves.size()); i++){
        int score = evaluateMove(board, PossibleMoves[i]);

        if(score > bestScore){
            bestScore = score;
            PrefferedMoves.clear();
            PrefferedMoves.push_back(PossibleMoves[i]);
        }
        else if(score == bestScore){
            PrefferedMoves.push_back(PossibleMoves[i]);
        }
    }
    return pickRandom(PrefferedMoves);
}

Data ComputerPlayer::generateMove(){
    cout << "Made to generate move for the computer" << endl;
    if(level == 1) {
        return genL1(b);
    }
    else if(level == 2){
        return genL2(b);
    }
    else if(level == 3){
        return genL3(b);
    }
    else if(level == 4){
        return genL4(b);
    }
    else{
        throw "Invalid Level";
    }
}

