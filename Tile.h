#ifndef TILE_H
#define TILE_H
#include <string>
#include "Piece.h"

using namespace std;

class Tile {
    string color;
    string name;
    Piece *piece;

    public:
        explicit Tile(string color = "", string name = "", Piece *piece = nullptr);

        Piece *getPiece() const;
        string getColor()const;
        string getName() const;
        void setPiece(Piece *p );
        void setColor(const string color);
        void setName(const string name);
};

#endif
