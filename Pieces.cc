#include "Tile.h"
#include "Piece.h"
#include "Pawn.h"
#include "Bishop.h"
#include "Knight.h"
#include "Rook.h"
#include "King.h"
#include "Queen.h"
#include "Constants.h"
#include <map>

using namespace std;

Pawn::Pawn(string color, Coord coord) : Piece{color, "pawn", coord} 
{}

// Return an adjacency matrix that has 
map<string, vector<Coord>> Pawn::generateValidMoves(vector<vector<Tile>> board) const
{
    string opponentColor = getColor() == CONST::WHITE ? CONST::BLACK : CONST::WHITE;


}