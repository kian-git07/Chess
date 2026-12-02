#include "terminal.h"
#include "Piece.h"
#include "Coord.h"

#include <iostream>
#include <sstream>

#include "Board.h"
#include "Constants.h"

using namespace std;

Terminal::Terminal(ostream &out, istream &in) : out{out}, in{in}
{}

void Terminal::display(const Board &board) {
    board.print();
}

Coord Terminal::getMove() {
    string square;
    if (!(in >> square)) cerr << "Cannot read a square from the terminal";
    return parseSquare(square);
}


// Returns the color name used in game messages.
static string colorName(const string &color) {
    if (color == CONST::WHITE || color == "white" || color == "White") return "White";
    if (color == CONST::BLACK || color == "black" || color == "Black") return "Black";
    cerr << "Unknown chess color";
    return "";
}

// Writes a whole or half-point score without trailing zeros.
static void writeScore(int halfPoints, ostream &out) {
    out << halfPoints / 2;
    if (halfPoints % 2 != 0) cout << ".5";
    out << '\n';
}

void Terminal::display(const char pieces[8][8]) const {
    for (int rank = 8; rank > 0; --rank) {
        out << rank << ' ';

        for (int file = 0; file < 8; ++file) {
            char piece = pieces[rank - 1][file];
            
            if (piece == ' ' || piece == '\0') {
                piece = (file + rank) % 2 == 0 ? ' ' : '_';
            }
            out << piece;
        }
        out << '\n';
    }
    out << "\n  abcdefgh\n";
}

void Terminal::showCheck(const string &player) const {
    out << colorName(player) << " is in check.\n";
}

void Terminal::showCheckmate(const string &winner) {
    const string name = colorName(winner);
    awardWin(name);
    out << "Checkmate! " << name << " wins!\n";
}

void Terminal::showStalemate() {
    ++whiteHalfPoints;
    ++blackHalfPoints;
    out << "Stalemate!\n";
}

void Terminal::showDraw()
{
    ++whiteHalfPoints;
    ++blackHalfPoints;
    out << "The game is a draw!" << endl;
}

void Terminal::showResignation(const string &resigned) {
    const string winner = colorName(resigned) == "White" ? "Black" : "White";
    awardWin(winner);
    out << winner << " wins!\n";
}

void Terminal::showFinalScore() const {
    out << "Final Score:\nWhite: ";
    writeScore(whiteHalfPoints, out);
    out << "Black: ";
    writeScore(blackHalfPoints, out);
}

void Terminal::awardWin(const string &winner) {
    if (winner == "White") whiteHalfPoints += 2;
    else blackHalfPoints += 2;
}

void Terminal::showModes() const
{
    out << "Choose from the following modes: " << endl;
    out << "\t1. Human vs Human" << endl;
    out << "\t2. Humuan vs Computer" << endl;
    out << "\t3. Computer vs Computer" << endl;
}

string Terminal::getName() const
{
    string name;
    out << "Please enter your name: ";
    in >> name;
    return name;
}

void Terminal::printPlayerMoveOp(const vector<Data> validMoves, const vector<vector<Tile>> &board) const
{
    out << "Made past player move op print" << endl;
    out << "Move options: " << endl;


    for (int i = 0; i < int(validMoves.size()); ++i)
    {
        // Note this piece should never be nullptr
        Piece *p = board[validMoves[i].getFrom().getX()]
                        [validMoves[i].getFrom().getY()]
                            .getPiece();

        if (p == nullptr)
            cerr << "A valid piece was nullptr";

        string sym = p->Sym();

        out << "\t" << sym << ": " << Coord::compName(validMoves[i].getFrom())
            << "->" << Coord::compName(validMoves[i].getTo());
    }
    out << endl;
}

Data Terminal::extractMove(const string input)
{
    string from, to = "";

    try {
        from = input.substr(0, 2);
        to = input.substr(4);
    } catch (...)
    {
        return Data{Coord{-1, -1}, Coord{-1, -1}};
    }
    return Data{Coord::compCoord(from), Coord::compCoord(to)};
}

bool Terminal::invalidMove(const Data move, const vector<Data> validMoves) const
{
    for (int i = 0; i < int(validMoves.size()); ++i)
        if (validMoves.at(i) == move)
            return false;
    return true;
}

// The move input should be Coordinate->Coordinate
// Ex. A2->H2
Data Terminal::getUserMove(const vector<Data> validMoves) const
{
    string input;
    in >> input;
    Data move = extractMove(input);

    while (invalidMove(move, validMoves))
    {
        out << "The move you inputed was not valid!" << endl;
        out << "Please try again" << endl;
        out << "Enter: ";
        in >> input;
        move = extractMove(input);
    }
    return move;
}