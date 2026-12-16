#include <iostream>

using namespace std;

int main()
{
    int **m = new int *[3];
    for (int rows = 0; rows < 3; ++rows)
    {
        m[rows] = new int[4]{};
    }

    for (int rows = 0; rows < 3; ++rows)
    {
        delete[] m[rows];
    }
    delete[] m;
}