#ifndef COORD_H
#define COORD_H
#include <string>

using namespace std;

class Coord {
    int x; // The index in the board array
    int y; // The index in the board array

    static string invalidCoordMsg(int x, int y);
    public:
    Coord(int x = -1, int y = -1);
    int getX() const;
    int getY() const;
    void setX(int x);
    void setY(int y);

    // Computes the letter name for a given coordinate in the array
    static string compName(int x, int y);

    // Merges two coordinate arrays
    static Coord *merge(const Coord c1[], const Coord c2[], int l1, int l2);
};

struct Nove
{
};

struct MovePrevNext{
    Coord CurrentPos;
    Coord NextPos;
    MovePrevNext(Coord CurrentPos, Coord NextPos);
};


#endif