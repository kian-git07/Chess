#ifndef TILE_H
#define TILE_H
#include <string>
#include "Piece.h"

using namespace std;

class Tile {
    Piece *piece;
    string color;
    string name;

  public:
    explicit Tile(string color, string name, Piece *piece = nullptr);

    string getPiece() const;
    string getColor()const;
    string getName() const;
    void setPiece(const Piece *p );
    void setColor(const string color);
    void setName(const string name);
};

#endif
