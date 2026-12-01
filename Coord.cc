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

Coord::Coord(int x, int y) : x{x}, y{y}
{}

bool Coord::operator!=(Coord c) const
{
    return x != c.getX() || y != c.getY();
}

bool Coord::operator==(Coord c) const { return !(*this != c); }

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

    char letter = 'A' + x;
    ostringstream oss;
    oss << letter << 8 - y;

    return oss.str();
}

string Coord::compName(Coord c) { return compName(c.getX(), c.getY()); }

Coord Coord::compCoord(string move)
{
    //cout << "x: " << move[0] << " y: " << move[1] << endl;
    int x = move[0] - 'A';
    int y = 7 - (move[1] - '1');

    return Coord{x, y};
}

ostream &operator<<(ostream &out, Coord c)
{
    out << "(" << c.getX() << ", " << c.getY() << ")";
    return out;
}