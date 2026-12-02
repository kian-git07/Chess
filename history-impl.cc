#include "history.h"

#include <filesystem>
#include <system_error>

#include "InputOutput.h"

using namespace std;

History::History() : 
    whiteHistory{}, 
    blackHistory{}, 
    lastMoveWhite{false} 
    {}

History::~History() {
}

void History::recordMove(const Data &move, const string &color) {
    if (color == "white" || color == "White") {
        whiteHistory.add(move);
        lastMoveWhite = true;
    } 
    
    else if (color == "black" || color == "Black") {
        blackHistory.add(move);
        lastMoveWhite = false;
    } 
    
    else cerr << "Unknown chess color";
}

vector<Data> History::movesNewestFirst() const {
    vector<Data> whiteMoves;
    vector<Data> blackMoves;

    for (const Data &move : whiteHistory) {
        whiteMoves.push_back(move);
    }

    for (const Data &move : blackHistory) {
        blackMoves.push_back(move);
    }

    bool takeWhite = lastMoveWhite;
    auto whiteIndex = whiteMoves.size();
    auto blackIndex = blackMoves.size();

    vector<Data> moves;
    while (whiteIndex > 0 || blackIndex > 0) {
        const vector<Data> &playerMoves = takeWhite ? whiteMoves : blackMoves;
        auto &index = takeWhite ? whiteIndex : blackIndex;

        if (index == 0) cerr << "Move history does not alternate";

        moves.push_back(playerMoves[index - 1]);
        --index;
        takeWhite = !takeWhite;
    }

    return moves;
}

bool History::writeLocal() {
    string fileName;
    return writeNextGame(fileName);
}

bool History::writeNextGame(string &savedFileName) {
    for (unsigned int game = 1; game != 0; ++game) {
        string fileName = "game" + to_string(game) + ".txt";
        error_code error;
        const auto status = filesystem::symlink_status(fileName, error);
        if (status.type() == filesystem::file_type::not_found) {
            if (!writeLocal(fileName)) return false;
            savedFileName.swap(fileName);
            return true;
        }
        if (error) return false;
    }
    return false;
}

bool History::writeLocal(const string &fileName) {
    try {
        const vector<Data> newestFirst = movesNewestFirst();
        vector<Data> playOrder;

        for (auto i = newestFirst.size(); i > 0; --i) {
            playOrder.push_back(newestFirst[i - 1]);
        }

        if (!InputOutput::writeMoves(fileName, playOrder)) return false;
        
    } catch (...) {
        return false;
    }

    whiteHistory = Queue{};
    blackHistory = Queue{};
    lastMoveWhite = false;
    return true;
}
