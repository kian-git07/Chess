#include "Piece.h"
#include "Constants.h"

Knight::Knight(string color) : Piece{color, "knight"}
{
    setSym(color == CONST::WHITE ? CONST::W_KNIGHT : CONST::B_KNIGHT);
}

Knight::~Knight() {}

vector<Coord> Knight::generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const
{
    return movesInDirections(piece, board, {{1, 2}, {2, 1}, {2, -1}, {1, -2},
                                            {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}}, false);
}
