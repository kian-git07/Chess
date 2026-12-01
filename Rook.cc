#include "Piece.h"
#include "Constants.h"

Rook::Rook(string color) : Piece{color, "rook"}
{
    setSym(color == CONST::WHITE ? CONST::W_ROOK : CONST::B_ROOK);
}

Rook::~Rook() {}

vector<Coord> Rook::generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const
{
    return movesInDirections(piece, board, {{1, 0}, {0, -1}, {-1, 0}, {0, 1}}, true);
}
