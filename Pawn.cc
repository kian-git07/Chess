#include "Piece.h"
#include "Tile.h"
#include "Constants.h"

Pawn::Pawn(string color, string symbol) : Piece{color, "pawn"}
{
    setSym(symbol);
}

Pawn::~Pawn() {}

bool Pawn::movedDouble() const { return duble; }
void Pawn::finishedDouble() { duble = true; }

Coord Pawn::enpassant(int x, int y, string opColor, vector<vector<Tile>> board) const
{
    if (y < 3) return Coord{-1, -1};
    for (int file : {x - 1, x + 1})
    {
        if (file < 0 || file >= static_cast<int>(board.size()) || y >= static_cast<int>(board[file].size()))
        {
            continue;
        }
        const Piece *neighbor = board[file][y].getPiece();
        if (neighbor && neighbor->Color() == opColor && neighbor->movedDouble())
        {
            return Coord{file, y};
        }
    }
    return Coord{-1, -1};
}

vector<Coord> Pawn::generateValidMoves(Coord currLoc, const vector<vector<Tile>> board) const
{
    vector<Coord> moves;
    const bool white = Color() == CONST::WHITE;
    const int x = currLoc.getX();
    const int y = currLoc.getY();
    const int direction = white ? -1 : 1;
    const int nextRank = y + direction;
    if (x < 0 || x >= static_cast<int>(board.size())
        || nextRank < 0 || nextRank >= static_cast<int>(board[x].size())) return moves;

    if (!board[x][nextRank].getPiece())
    {
        moves.push_back(Coord{x, nextRank});

        const int startRank = white ? 6 : 1;
        const int doubleRank = nextRank + direction;
        if (y == startRank && !hasMoved()
            && doubleRank < static_cast<int>(board[x].size())
            && !board[x][doubleRank].getPiece())
        {
            moves.push_back(Coord{x, doubleRank});
        }
    }
    const Coord enp = enpassant(x, y, white ? CONST::BLACK : CONST::WHITE, board);
    if (enp != Coord{-1, -1}) moves.push_back(enp);
    return moves;
}

vector<Coord> Pawn::generateValidMoves(const Piece *piece, const vector<vector<Tile>> &board) const
{
    if (!piece) return {};
    for (int x = 0; x < static_cast<int>(board.size()); ++x)
    {
        for (int y = 0; y < static_cast<int>(board[x].size()); ++y)
        {
            if (board[x][y].getPiece() == piece) return generateValidMoves(Coord{x, y}, board);
        }
    }
    return {};
}
