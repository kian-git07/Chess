#include "Piece.h"
#include "Constants.h"

Queen::Queen(string color) : Piece{color, "queen"}
{
    setSym(color == CONST::WHITE ? CONST::W_QUEEN : CONST::B_QUEEN);
}

Queen::~Queen() {}

vector<Coord> Queen::generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const
{
    return movesInDirections(piece, board, {{1, 0}, {1, -1}, {0, -1}, {-1, -1},
                                            {-1, 0}, {-1, 1}, {0, 1}, {1, 1}}, true);
}
