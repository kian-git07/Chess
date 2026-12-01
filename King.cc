#include "Piece.h"
#include "Constants.h"

King::King(string color) : Piece{color, "king"}
{
    setSym(color == CONST::WHITE ? CONST::W_KING : CONST::B_KING);
}

King::~King() {}

vector<Coord> King::generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const
{
    auto moves = movesInDirections(piece, board, {{1, 0}, {1, -1}, {0, -1}, {-1, -1},
                                                 {-1, 0}, {-1, 1}, {0, 1}, {1, 1}}, false);
    if (!piece || piece->hasMoved()) return moves;

    const string color = piece->Color();
    const int rank = color == CONST::WHITE ? 7 : 0;
    const string &rookSymbol = color == CONST::WHITE ? CONST::W_ROOK : CONST::B_ROOK;
    const Coord start{4, rank};
    Position position = getPosition(board);
    if (!onBoard(start, position) || position[4][rank] != piece || isAttacked(start, color, position))
    {
        return moves;
    }

    position[4][rank] = nullptr;
    for (int rookFile : {0, 7})
    {
        const Coord corner{rookFile, rank};
        if (!onBoard(corner, position)) continue;
        const Piece *rook = position[rookFile][rank];
        if (!rook || rook->Sym() != rookSymbol || rook->Color() != color || rook->hasMoved()) continue;
        if (!clearPath(start, corner, position)) continue;

        const int step = rookFile == 0 ? -1 : 1;
        const int crossingFile = 4 + step;
        if (isAttacked(Coord{crossingFile, rank}, color, position)) continue;

        Position castled = position;
        castled[rookFile][rank] = nullptr;
        castled[crossingFile][rank] = rook;
        const Coord destination{crossingFile + step, rank};
        if (!isAttacked(destination, color, castled)) moves.push_back(destination);
    }
    return moves;
}
