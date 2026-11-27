#include "Piece.h"
#include "Coord.h"
#include "Constants.h"
#include <string>
#include <vector>
#include <map>
#include <iostream>

using namespace std;

Piece::Piece(string color, string type) : color{color}, id{id} {}

string Piece::Color() const { return color; }

string Piece::Id() const { return id; }

string Piece::Sym() const { return symbol; }

void Piece::setSym(string symbol) { this->symbol = symbol; }

bool Pawn::movedDouble() const { return duble; }
void Pawn::finishedDouble() { duble = true; }

Coord Pawn::enpassant(int x, int y, string opColor, vector<vector<Tile>> board) const
{
    if (y < 3) return Coord{-1, -1}; // Impossible to have enpassant possible

    if (x > 0 && board.at(x - 1).at(y).getPiece()->Color() == opColor)
        if (board.at(x - 1).at(y).getPiece()->movedDouble() == true)
            return Coord{x - 1, y};

    else if (x < board.size() && board.at(x + 1).at(y).getPiece()->Color() == opColor)
        if (board.at(x + 1).at(y).getPiece()->movedDouble() == true)
            return Coord{x + 1, y};
    return Coord{-1, -1};
}

vector<Coord> Pawn::generateValidMoves(Coord currLoc,const vector<vector<Tile>> board) const
{
    vector<Coord> validCoords;
    string opColor = (Color() == CONST::WHITE) ? CONST::BLACK : CONST::WHITE;
    int x = currLoc.getX();
    int y = currLoc.getY();

    if (y <= 0)
    {
        cerr << "Got a y value less than or equal to 0 in generating a valid move!" << endl;
        throw;
    }

    // Note, a pawn should never be on the 0 square, it will always promote
    if (y > 0 && board.at(x).at(y - 1).getPiece() == nullptr) 
        validCoords.push_back(Coord{x, y - 1});


    // Checking for enpassant
    Coord enp = enpassant(x, y, opColor, board);
    if (enp != Coord{-1, -1}) validCoords.push_back(enp);
    return validCoords;
}