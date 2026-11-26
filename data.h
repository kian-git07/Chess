#ifndef DATA_H
#define DATA_H

#include <iostream>

#include "coord.h"

using namespace std;

class Data {

    Coord from; 
    Coord to;
    char promotion = '\0'; // For pawns, when applicable.

    public:

        Data(Coord from, Coord to);
        Data(Coord from, Coord to, char promotion);

        friend ostream &operator<<(ostream &out, const Data &move);
};

#endif
