#ifndef COORD_H
#define COORD_H
#include <string>

using namespace std;

class Coord {
    int x; // The index in the board array
    int y; // The index in the board array

    static string invalidCoordMsg(int x, int y);
    public:
    Coord(int x, int y);
    bool operator!=(Coord c) const;
    int getX() const;
    int getY() const;
    void setX(int x);
    void setY(int y);

    // Computes the letter name for a given coordinate in the array
    static string compName(int x, int y);
};

struct MovePrevNext{
    Coord CurrentPos;
    Coord NextPos;
    MovePrevNext(Coord CurrentPos, Coord NextPos);
};


#endif