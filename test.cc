#include <iostream>
#include <sstream>

using namespace std;

string line(int size)
{
    ostringstream os;
    string line = "----";
    os << "\033[1m"; // TODO: is this allowed?
    for (int i = 0; i < size; ++i)
        os << line;
    os << line[0] << endl;
    os << "\033[0m";
    return os.str();
}

void print(int s1, int s2)
{
    cout << "x: " << s1 << " y: " << s2 << endl;
    ostringstream os;
    string box = "|   ";
    string numOffset = "  ";
    int xsize = s1;
    int ysize = s2;
    
    os << numOffset << line(xsize);
    for (int num = ysize; num > 0; --num)
    {
        os << num << " ";
        for (int i = 0; i < xsize; ++i)
            os << box;
        os << "|" << endl;
        os << numOffset << line(xsize);
    }

    os << numOffset;
    for (char c = 'A'; c < 'I'; ++c)
    {
        os << "  " << c << " ";
    }
    os << endl;
    cout << os.str();
}


int main(int argc, char *argv[])
{
    int sizex;
    int sizey;
    istringstream is{argv[1]};
    is >> sizex;
    istringstream is1{argv[2]};
    is1 >> sizey;
    
    cout << "Made here" << endl;
    print(sizex, sizey);
    cout << "Made past" << endl;
    return 0;
}