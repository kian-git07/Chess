#include "Controller.h"
#include "Player.h"
#include "Board.h"
#include <memory>

int main(int argc, char *argv[])
{
    int size;
    Terminal t{cout, cin};

    cout << "Enter size of board: ";
    cin >> size;
    Board b{size, size};

    string player1 = argv[1];
    string player2 = argv[2];
    int level = stoi(argv[3]);

    unique_ptr<Player> p1;
    unique_ptr<Player> p2;

    Controller ct{b, cout, cin};

    if (player1 == "human")
    {
        unique_ptr<HumanPlayer> p1 = make_unique<HumanPlayer>(CONST::WHITE, t, b);
    } else
    {
        unique_ptr<ComputerPlayer> p1 = make_unique<ComputerPlayer>(level, CONST::WHITE, b);
    }

    if (player2 == "human")
    {
        unique_ptr<HumanPlayer> p2 = make_unique<HumanPlayer>(CONST::BLACK, t , b);
    } else 
    {
        unique_ptr<ComputerPlayer> p2 = make_unique<ComputerPlayer>(level , CONST::BLACK, b);
    }

    ct.start(p1.get(), p2.get());

    return 0;
}