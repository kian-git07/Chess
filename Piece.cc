#include "Piece.h"
#include "Coord.h"
#include <string>
#include <iostream>

using namespace std;

Piece::Piece(string color, string type) : color{color}, type{type} {}

string Piece::getColor() const { return color; }

string Piece::getType() const { return type; }