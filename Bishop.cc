#include "Piece.h"
#include "Constants.h"

Bishop::Bishop(string color) : Piece{color, "bishop"}
{
    setSym(color == CONST::WHITE ? CONST::W_BISHOP : CONST::B_BISHOP);
}

Bishop::~Bishop() {}

vector<Coord> Bishop::generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const
{
    return movesInDirections(piece, board, {{1, 1}, {1, -1}, {-1, -1}, {-1, 1}}, true);
}
