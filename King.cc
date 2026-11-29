#include "Piece.h"
#include "Constants.h"

King::King(string color) : Piece{color, "king"}
{
    setSym(color == CONST::WHITE ? CONST::W_KING : CONST::B_KING);
}

vector<Coord> King::generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const
{}
