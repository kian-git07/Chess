#include "Coord.h"
#include <iostream>
#include <sstream>

using namespace std;

string Coord::invalidCoordMsg(int x, int y)
{   
    ostringstream oss;
    oss << "Coordinate (" << x << ',' << y << ") is not valid" << endl;
    return oss.str();
}

Coord::Coord(string name, int x, int y) : name{name}, x{x}, y{y}
{
    if (x < 0 || y < 0)
        cerr << invalidCoordMsg(x, y);
    if (name == "")
        cerr << "Given name was blank" << endl;
}

int Coord::getX() const { return x; }
int Coord::getY() const { return y; }
void Coord::setX(int x) { this->x = x; }
void Coord::setY(int y) { this->y = y; }

string Coord::compName(int x, int y)
{
    if (x < 0 || y < 0)
    {
        cerr << invalidCoordMsg(x, y);
        return "";
    }

    char letter = 'H' - x;
    ostringstream oss;
    oss << letter << y;

    return oss.str();
}