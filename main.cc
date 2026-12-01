#include "Controller.h"
#include "Player.h"
#include "Board.h"
#include <memory>
#include <sstream>

int main()
{
    int size = 8;
    Terminal t{cout, cin};

    //cout << "Enter size of board: ";
    //cin >> size;
    //cin.ignore();

    cout << "Before board" << endl;
    Board b{size, size};
    cout << "After board" << endl;

    string line;
    cout << "Game type?";
    //getline(cin, line); // TODO: THIS NEED TO BE UNCOMMENTED
    /*
    istringstream is{line};
    string player1, player2;
    int level;

    is >> player1;
    is >> player2;
    level = int(player2[player2.length() - 1]);
    */

    unique_ptr<Player> p1;
    unique_ptr<Player> p2;

    cout << "Made here" << endl;
    Controller ct{b, cout, cin};

    //cout << "player1 : player2 " << player1 << " : " << player2 << endl;
    string player1 = "human";
    string player2 = "computer";
    int level = 1;

    if (player1 == "human")
    {
        cout << "p1 is human" << endl;
        unique_ptr<HumanPlayer> p1 = make_unique<HumanPlayer>(CONST::WHITE, t, b);
    } else
    {
        cout << "p1 is computer" << endl;
        unique_ptr<ComputerPlayer> p1 = make_unique<ComputerPlayer>(level, CONST::WHITE, b);
    }

    if (player2 == "human")
    {
        cout << "p2 is human" << endl;
        unique_ptr<HumanPlayer> p2 = make_unique<HumanPlayer>(CONST::BLACK, t , b);
    } else 
    {
        cout << "p2 is computer" << endl;
        unique_ptr<ComputerPlayer> p2 = make_unique<ComputerPlayer>(level , CONST::BLACK, b);
    }

    ct.start(p1.get(), p2.get());

    return 0;
}