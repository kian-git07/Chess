#ifndef COORD_H
#define COORD_H
#include <string>

using namespace std;

class Coord {
    string name; // The letter portion with the coord i.e. E4
    int indx_x; // The index in the board array
    int indx_y; // The index in the board array

    public:
    int getX() const;
    int getY() const;
    void setX(int x);
    void setY(int y);

    // Computes the letter name for a given coordinate in the array
    static string compName(int x, int y);

    // Merges two coordinate arrays
    static Coord *merge(const Coord c1[], const Coord c2[], int l1, int l2);
};

#endif