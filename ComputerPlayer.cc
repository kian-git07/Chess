#include <iostream>
#include <string>
#include "Coord.h"
#include "Player.h"
#include "Tiles.h"
#include "Piece.h"
#include <vector>

uisng namespace std;

ComputerPlayer::ComputerPlayer(string level, string color):
level{level}, color{color} {}

Coord ComputerPlayer::genL1(Bord &board){
    Tile **tiles = board.getBoard();
    vector<Coord> initialPos;
    vector<Coord> finalPos;
    for(int row=0; row<8; row++){
        for(int col=0; col<8; col++){
            tiles[row][col].getPiece()
            if(piece.getColor()!=color){
                continue;
            }
            if(piece == nullptr){
                continue;
            }
            initalPos.push_back(Coord{row, col});
            vector<Coord> moves = piece->generateMove();
            for(int i=0; i<moves.size(); i++){
                finalPos.push_back(moves[i]);
            }
        }


    }
}
