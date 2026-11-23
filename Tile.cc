#include "Piece.h"
#include "Tile.h"
#include <string>
#include <iostream>

Tile::Tile(string color, string name, Piece *piece) : piece{piece}, color{color}, name{name}
{}

Piece *Tile::getPiece() const { return piece; }
string Tile::getColor() const { return color; }
string Tile::getName() const { return name; }

void Tile::setPiece(Piece *p)
{
    delete piece;
    piece = p;
}

void Tile::setColor(const string color) { this->color = color; }

void Tile::setName(const string name) { this->name = name; }