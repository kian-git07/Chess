#include "InputOutput.h"

#include <fstream>
#include <sstream>

using namespace std;

InputOutput::~InputOutput() {
}

// Converts a chess square to zero-based file and rank indices.
Coord InputOutput::parseSquare(const string &square) {
    if (square.size() != 2 || 
        square[0] < 'a' || 
        square[0] > 'h' ||
        square[1] < '1' || 
        square[1] > '8') {
            
            throw "Invalid chess square";
        }

    Coord coord{};
    coord.setX(square[0] - 'a');
    coord.setY(square[1] - '1');
    return coord;
}

Queue InputOutput::readMoves(const string &fileName) {
    ifstream file{fileName};
    if (!file) throw "Cannot open saved moves";

    Queue moves;
    string line;
    while (getline(file, line)) {
        istringstream input{line};
        string command;
        string from;
        string to;
        string promotion;
        if (!(input >> command)) continue;
        if (command != "move" || !(input >> from >> to)) {
            throw "Invalid move in saved file";
        }
        Coord fromSquare = parseSquare(from);
        Coord toSquare = parseSquare(to);

        if (input >> promotion) {
            string extra;

            if (promotion.size() != 1 || (input >> extra)) {
                throw "Invalid move in saved file";
            }

            moves.add(Data{fromSquare, toSquare, promotion[0]});

        } else moves.add(Data{fromSquare, toSquare});
    }

    if (file.bad()) throw "Cannot read saved moves";

    return moves;
}

bool InputOutput::writeMoves(const string &fileName, const vector<Data> &moves) {
    
    ofstream file{fileName};

    if (!file) return false;

    for (const Data &move : moves) {
        if (!(file << move << '\n')) return false;
    }

    file.close();
    return !file.fail();
}
