#include "Board.h"
#include <vector>
#include <iostream>
#include <sstream>
#include <memory>

using namespace std;

string Board::computeColor(int x, int y) { return ((x + y) % 2 == 0) ? "w" : "b"; }
string Board::computeName(int x, int y) 
{
    if (x < 0 || y < 0 || x > xsize || y > ysize)
    {
        cerr << "There is an error with the name computations" << endl;
        throw;
    }
    ostringstream os;
    os << char('H' - x) << y + 1;
}

Board::Board(int xsize = 8, int ysize = 8) : xsize{xsize}, ysize{ysize}
{
    for (int i = 0; i < xsize; ++i)
    {
        board.push_back(vector<Tile>());
        for (int j = 0; j < ysize; ++j)
            board.at(j).push_back(Tile(computeName(i, j), computeColor(i, j), nullptr));
    }
}

string line(int len) 
{
    ostringstream os;
    string line = "----";

    os << "\033[1m";

    for (int i = 0; i < len; ++i)
        os << line;
    os << line[0] << endl;
    os << "\033[0m";

    return os.str();
}

string Board::print() const
{
    ostringstream os;
    string box = "|  ";
    string numOffset = "  ";

    int xIndex = 0;
    int yIndex = 0;

    for (int num = ysize; num > 0; --num)
    {
        os << num << " ";
        for (int i = 0; i < xsize; ++i)
        {
            Piece *p = board[xIndex][yIndex].getPiece();
            os << (p == nullptr ? " " : p->getSym());
            ++yIndex;
        }
        os << "|" << endl;
        os << numOffset << line(xsize);
        ++xIndex;
    }
    os << numOffset;
    for (char c = 'A'; c < 'I'; ++c)
    {
        os << "  " << c << " ";
    }
    os << endl;
    return os.str();
}

vector<vector<Tile>> Board::getBoard() const { return board; }
int Board::getXsize() const { return xsize; }
int Board::getYsize() const { return ysize; }

ostream &operator<<(ostream &out, const Board b) { out << b; }
istream &operator>>(istream &in, Board board)
{

}