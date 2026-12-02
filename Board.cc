#include "Piece.h"
#include "Board.h"
#include "Constants.h"
#include <vector>
#include <iostream>
#include <sstream>
#include <memory>

using namespace std;

string Board::computeColor(int x, int y) { return ((x + y) % 2 == 0) ? CONST::WHITE : CONST::BLACK; }
string Board::computeName(int x, int y) 
{
    if (x < 0 || y < 0 || x > xsize || y > ysize)
    {
        cerr << "There is an error with the name computations" << endl;
    }
    ostringstream os;
    os << char('H' - x) << y + 1;
    return os.str();
}

void Board::setPieces()
{
    setEmpty();

    board.at(0).at(0).setPiece(new Rook{CONST::BLACK});
    board.at(1).at(0).setPiece(new Knight{CONST::BLACK});
    board.at(2).at(0).setPiece(new Bishop{CONST::BLACK});
    board.at(3).at(0).setPiece(new Queen{CONST::BLACK});
    board.at(4).at(0).setPiece(new King{CONST::BLACK});
    board.at(5).at(0).setPiece(new Bishop{CONST::BLACK});
    board.at(6).at(0).setPiece(new Knight{CONST::BLACK});
    board.at(7).at(0).setPiece(new Rook{CONST::BLACK});

    board.at(0).at(7).setPiece(new Rook{CONST::WHITE});
    board.at(1).at(7).setPiece(new Knight{CONST::WHITE});
    board.at(2).at(7).setPiece(new Bishop{CONST::WHITE});
    board.at(3).at(7).setPiece(new Queen{CONST::WHITE});
    board.at(4).at(7).setPiece(new King{CONST::WHITE});
    board.at(5).at(7).setPiece(new Bishop{CONST::WHITE});
    board.at(6).at(7).setPiece(new Knight{CONST::WHITE});
    board.at(7).at(7).setPiece(new Rook{CONST::WHITE});

    for (int i = 0; i < 8; ++i)
    {
        board.at(i).at(1).setPiece(new Pawn{CONST::BLACK, CONST::B_PAWN});
        board.at(i).at(6).setPiece(new Pawn{CONST::WHITE, CONST::W_PAWN});
    }
}

void Board::setEmpty()
{
    for (int i = 0; i < xsize; ++i)
    {
        for (int j = 0; j < ysize; ++j)
        {
            delete board.at(i).at(j).getPiece();
            board.at(i).at(j).setPiece(nullptr);
        }
    }
}

Board::Board(int xsize, int ysize) : xsize{xsize}, ysize{ysize}
{
    for (int i = 0; i < xsize; ++i)
    {
        board.push_back(vector<Tile>());
        for (int j = 0; j < ysize; ++j)
            board.at(i).push_back(Tile(computeColor(i, j), computeName(i, j), nullptr));
    }
    setPieces();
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
    string box = "| ";
    string numOffset = "  ";

    int xIndex = 0;
    int yIndex = 0;

    os << numOffset << line(xsize);
    for (int num = ysize; num > 0; --num)
    {
        os << num << " ";
        for (int i = 0; i < xsize; ++i)
        {
            Piece *p = board[xIndex][yIndex].getPiece();
            string tileColor = board[xIndex][yIndex].getColor();

            os << box;
            //os << (p == nullptr ? " " : p->Sym());
            os << (p == nullptr ?  (tileColor == CONST::WHITE ? CONST::BLACK_TILE : CONST::WHITE_TILE) : p->Sym());
            os << " ";
            ++xIndex;
        }
        os << "|" << endl;
        os << numOffset << line(xsize);
        ++yIndex;
        xIndex = 0;
    }
    os << numOffset;
    for (char c = 'A'; c < 'I'; ++c)
    {
        os << "  " << c << " ";
    }
    os << endl;
    return os.str();
}

vector<vector<Tile>> &Board::getBoard() { return board; }
int Board::getXsize() const { return xsize; }
int Board::getYsize() const { return ysize; }

ostream &operator<<(ostream &out, const Board b) 
{
    out << b.print();
    return out;
}

void Board::move(const Data pos)
{
    Coord from = pos.getFrom();
    Coord to = pos.getTo();

    Piece *fromPiece = board.at(from.getX()).at(from.getY()).getPiece();
    Piece *toPiece = board.at(to.getX()).at(to.getY()).getPiece();
    //cout << "Form : " << fromPiece << endl;
    //cout << "To : " << toPiece << endl;

    board.at(from.getX()).at(from.getY()).setPiece(nullptr); // Set from tile piece position to nullptr
    board.at(to.getX()).at(to.getY()).setPiece(nullptr);

    board.at(to.getX()).at(to.getY()).setPiece(fromPiece);   // Set to position to the new piece
    delete toPiece; // Safe as empty piece should always be nullptr
}
