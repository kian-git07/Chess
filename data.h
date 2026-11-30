#ifndef DATA_H
#define DATA_H

#include <iostream>

#include "Coord.h"

using namespace std;

class Data {

    Coord from; 
    Coord to;
    char promotion = '\0'; // For pawns, when applicable.

    public:
        Coord getFrom();
        Coord getTo();

        Data(Coord from, Coord to);
        Data(Coord from, Coord to, char promotion);

        Coord getFrom() const;
        Coord getTo() const;

        friend ostream &operator<<(ostream &out, const Data &move);
};

#endif
