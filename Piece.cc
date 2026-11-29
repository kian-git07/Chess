#include "Piece.h"
#include "Coord.h"
#include "Constants.h"
#include <string>
#include <vector>
#include <map>
#include <iostream>

using namespace std;

Piece::Piece(string color, string symbol) : color{color}, symbol{symbol} {}

string Piece::Color() const { return color; }

string Piece::Sym() const { return symbol; }

void Piece::setSym(string symbol) { this->symbol = symbol; }
