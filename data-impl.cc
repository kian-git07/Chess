#include "data.h"

#include <ostream>

using namespace std;

Data::Data(Coord from, Coord to) :
    from{from},
    to{to}
{}

Data::Data(Coord from, Coord to, char promotion) :
    from{from},
    to{to},
    promotion{promotion} {
        
    if (promotion >= 'a' && promotion <= 'z') {
        this->promotion = static_cast<char>(promotion - 'a' + 'A');
    }

    if (this->promotion != 'Q' && 
        this->promotion != 'R' &&
        this->promotion != 'B' && 
        this->promotion != 'N') {

        cerr << "Invalid promotion piece";
    }
}

// Writes a square stored as zero-based file and rank indices.
static void writeSquare(ostream &out, Coord square) {
    out << static_cast<char>('a' + square.getX())
        << static_cast<char>('8' - square.getY());
}

Coord Data::getTo() { return to; }
Coord Data::getFrom() { return from; }
Coord Data::getTo() const { return to; }
Coord Data::getFrom() const { return from; }

bool Data::operator==(const Data &d) const { return (from == d.getFrom() && to == d.getTo()); }

ostream &operator<<(ostream &out, const Data &move) {
    out << "move ";
    writeSquare(out, move.from);
    out << ' ';
    writeSquare(out, move.to);
    if (move.promotion != '\0') out << ' ' << move.promotion;
    return out;
}
