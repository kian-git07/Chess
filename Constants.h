#ifndef CONSTANTS_H
#define CONSTANTS_H
#include <string>

using std::string;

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
};

#endif
