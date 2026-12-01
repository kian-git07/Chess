#ifndef HISTORY_H
#define HISTORY_H

#include <string>
#include <vector>

#include "queue.h"

using namespace std;

class History {
    Queue whiteHistory;
    Queue blackHistory;
    bool lastMoveWhite;

    public:

        History();
        ~History();

        // Records an accepted move in the given colors (players) history
        void recordMove(const Data &move, const string &color);

        // Returns moves newest first without removing them
        vector<Data> movesNewestFirst() const;

        // Saves to the first unused gameN.txt and clears both queues on success
        bool writeLocal();

        // Saves to the first unused gameN.txt and reports its name on success
        bool writeNextGame(string &savedFileName);

        // Saves moves to the named file, clearing both queues on success and preserving them on failure
        bool writeLocal(const string &fileName);
};

#endif
