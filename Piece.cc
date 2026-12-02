#include "Piece.h"
#include "Constants.h"
#include "Tile.h"
#include "data.h"
#include <cstdlib>

using namespace std;

Piece::~Piece() {}

Piece::Piece(string color, string type) : color{color}, id{type} {}

bool Piece::movedDouble() const { return false; }

bool Piece::hasMoved() const { return moved; }

void Piece::markMoved() { moved = true; }

string Piece::Color() const { return color; }

string Piece::Sym() const { return symbol; }

string Piece::Id() const { return id; }

void Piece::setSym(string symbol) { this->symbol = symbol; }

bool Piece::checkValidMove(Coord coord, const vector<vector<Tile>> &board) const
{
    for (Coord move : generateValidMoves(this, board))
    {
        if (!(move != coord)) return true;
    }
    return false;
}

Piece::Position Piece::getPosition(const vector<vector<Tile>> &board)
{
    Position position;
    position.reserve(board.size());
    for (const auto &file : board)
    {
        auto &pieces = position.emplace_back();
        pieces.reserve(file.size());
        for (const Tile &tile : file) pieces.push_back(tile.getPiece());
    }
    return position;
}

bool Piece::onBoard(Coord square, const Position &position)
{
    int x = square.getX();
    int y = square.getY();
    return x >= 0 && y >= 0 && static_cast<size_t>(x) < position.size() && static_cast<size_t>(y) < position[x].size();
}

// The endpoints must lie on the same rank, file, or diagonal.
bool Piece::clearPath(Coord from, Coord to, const Position &position)
{
    int dx = (to.getX() > from.getX()) - (to.getX() < from.getX());
    int dy = (to.getY() > from.getY()) - (to.getY() < from.getY());
    int x = from.getX() + dx;
    int y = from.getY() + dy;
    while (x != to.getX() || y != to.getY())
    {
        if (!onBoard(Coord{x, y}, position) || position[x][y]) return false;
        x += dx;
        y += dy;
    }
    return true;
}

bool Piece::isAttacked(Coord square, const string &color, const Position &position)
{
    if (!onBoard(square, position)) return false;
    for (int x = 0; x < static_cast<int>(position.size()); ++x)
    {
        for (int y = 0; y < static_cast<int>(position[x].size()); ++y)
        {
            const Piece *attacker = position[x][y];
            //cout << "Got peice (x, y) " << "(" << x << ", " << y << ")" << endl;
            //cout << "atk : " << attacker << endl;

            if (attacker != nullptr)
            {
                //cout << "Attacker is not nullptr" << endl;
                //cout << "Color: " << attacker->Color();
            }

            if (attacker == nullptr || attacker->Color() == color)
            {
                //cout << "atk: " << attacker << endl;
                continue;
            }
            //cout << "Piece is valid" << endl;
            int dx = square.getX() - x;
            int dy = square.getY() - y;
            int horizontal = abs(dx);
            int vertical = abs(dy);
            if (horizontal == 0 && vertical == 0) continue;

            const string &type = attacker->Id();
            if (type == "king" && horizontal <= 1 && vertical <= 1) return true;
            if (type == "knight" && horizontal * vertical == 2) return true;
            if (type == "pawn" || attacker->Sym() == CONST::W_PAWN || attacker->Sym() == CONST::B_PAWN)
            {
                int forward = attacker->Color() == CONST::WHITE ? -1 : 1;
                if (horizontal == 1 && dy == forward) return true;
            }

            //cout << "Made past first set of checks" << endl;

            bool straight = dx == 0 || dy == 0;
            bool diagonal = horizontal == vertical;
            if (((straight && (type == "rook" || type == "queen"))
                 || (diagonal && (type == "bishop" || type == "queen")))
                && clearPath(Coord{x, y}, square, position))
            {
                //cout << "Made into clearPath check" << endl;
                return true;
            }
            //cout << "made past second set of checks" << endl;
        }
    }
    return false;
}

vector<Coord> Piece::movesInDirections(const Piece *piece, const vector<vector<Tile>> &board,
                                       initializer_list<array<int, 2>> directions, bool sliding)
{
    if (!piece) return {};

    Position position = getPosition(board);
    Coord from{-1, -1};
    Coord king{-1, -1};
    for (int x = 0; x < static_cast<int>(position.size()); ++x)
    {
        for (int y = 0; y < static_cast<int>(position[x].size()); ++y)
        {
            const Piece *occupant = position[x][y];
            if (occupant == piece) from = Coord{x, y};
            if (occupant && occupant->Id() == "king" && occupant->Color() == piece->Color())
            {
                king = Coord{x, y};
            }
        }
    }
    if (!onBoard(from, position)) return {};

    vector<Coord> moves;
    position[from.getX()][from.getY()] = nullptr;
    for (const auto &[dx, dy] : directions)
    {
        int x = from.getX() + dx;
        int y = from.getY() + dy;
        while (onBoard(Coord{x, y}, position))
        {
            const Piece *occupant = position[x][y];
            if (occupant && (occupant->Color() == piece->Color() || occupant->Id() == "king")) break;

            Coord destination{x, y};
            position[x][y] = piece;
            Coord defendedSquare = piece->Id() == "king" ? destination : king;
            if (!isAttacked(defendedSquare, piece->Color(), position)) moves.push_back(destination);
            position[x][y] = occupant;

            if (!sliding || occupant) break;
            x += dx;
            y += dy;
        }
    }
    return moves;
}

bool Piece::checkSquareAttacked(Coord square, const string &color, const vector<vector<Tile>> &board,
                                const Data *move)
{
    //cout << "Made into square attacked functions" << endl;
    Position position = getPosition(board);
    if (move)
    {
        const Coord from = move->getFrom();
        const Coord to = move->getTo();
        position[to.getX()][to.getY()] = position[from.getX()][from.getY()];
        position[from.getX()][from.getY()] = nullptr;
    }
    //cout << "made to return statement" << endl;
    return isAttacked(square, color, position);
}
