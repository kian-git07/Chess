#include "Piece.h"
#include "Coord.h"
#include <string>
#include <vector>
#include <map>
#include <iostream>

using namespace std;

Piece::Piece(string color, string type) : color{color}, id{id} {}

string Piece::getColor() const { return color; }

string Piece::getId() const { return id; }

string Piece::getSym() const { return symbol; }

void Piece::setSym(string symbol) { this->symbol = symbol; }

map<Piece *, vector<Coord>> Pawn::generateValidMoves(const vector<vector<Tile>> board) const
{

}