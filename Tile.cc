#include "Piece.h"
#include "Tile.h"
#include <string>
#include <iostream>

Tile::Tile(Piece *piece, string color, string name) : piece{piece}, color{color}, name{name}
{}

