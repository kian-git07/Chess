#include "Controller.h"
#include "Player.h"

int main(int argc, char *argv[])
{
    int size;
    Terminal t{cout, cin};

    cout << "Enter size of board: ";
    cin >> size;

    Controller ct{size, size, cout, cin};

    string player1 = argv[1];
    string player2 = argv[2];
    string level = argv[3];

    unique_ptr<Player> p1;
    unique_ptr<Player> p2;

    if (player1 == "human")
    {
        unique_ptr<HumanPlayer> p1 = make_unique<HumanPlayer>(CONST::WHITE, t);
    } else
    {
        unique_ptr<ComputerPlayer> p1 = make_unique<ComputerPlayer>(CONST::WHITE, t);
    }

    if (player2 == "human")
    {
        unique_ptr<HumanPlayer> p2 = make_unique<HumanPlayer>(CONST::BLACK, t);
    } else 
    {
        unique_ptr<ComputerPlayer> p2 = make_unique<ComputerPlayer>(CONST::BLACK, t);
    }

    ct.start(p1.get(), p2.get());

    return 0;
}