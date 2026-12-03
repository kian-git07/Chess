#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>
#include <vector>

using namespace std;

struct CONST
{
    CONST() = delete;

    static inline const string W_PAWN = "P";
    static inline const string W_QUEEN = "Q";
    static inline const string W_KING = "K";
    static inline const string W_KNIGHT = "N";
    static inline const string W_BISHOP = "B";
    static inline const string W_ROOK = "R";

    static inline const string B_PAWN = "p";
    static inline const string B_QUEEN = "q";
    static inline const string B_KING = "k";
    static inline const string B_KNIGHT = "n";
    static inline const string B_BISHOP = "b";
    static inline const string B_ROOK = "r";

    static inline const string WHITE = "w";
    static inline const string BLACK = "b";

    static inline const int XSIZE = 8;
    static inline const int YSIZE = 8;

    static inline const vector<string> pieceIndex = { "Pawn", "Queen", "King", "Knight", "Bishop", "Rook" };
    static inline const string WHITE_TILE = " ";
    static inline const string BLACK_TILE = "#";
};

#endif
