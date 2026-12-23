#include <iostream>
using namespace std;

class Matrix2D
{
    private:
        int** data;   // array of row pointers
        int rows;
        int cols;

    public:
        Matrix2D(int r, int c) : data(nullptr), rows(r), cols(c)
        {
            if (rows > 0 && cols > 0)
            {
                data = new int*[rows];
                for (int i = 0; i < rows; ++i)
                    *(data + i) = new int[cols]();
            }
            else
            {
                rows = cols = 0;
            }
        }

        Matrix2D(const Matrix2D& other) : data(nullptr), rows(other.rows), cols(other.cols)
        {
            if (rows > 0 && cols > 0)
            {
                data = new int*[rows];                                      // 1. allocate a new array of row pointers
                for (int i = 0; i < rows; ++i)
                {
                    *(data + i) = new int[cols];                            // 2. allocate each new row
                    for (int j = 0; j < cols; ++j)
                        *(*(data + i) + j) = *(*(other.data + i) + j);      // 3. copy each element
                }
            }
            cout << "[copy constructor]\n";
        }

        // Copy assignment is not implemented yet: delete it so a shallow copy cannot happen by accident
        Matrix2D& operator=(const Matrix2D&) = delete;

        ~Matrix2D()
        {
            for (int i = 0; i < rows; ++i)
                delete[] *(data + i);   // free each row first
            delete[] data;              // then free the array of row pointers
        }

        int get(int i, int j) const { return *(*(data + i) + j); }
        void set(int i, int j, int value) { *(*(data + i) + j) = value; }

        void print(const char* name) const
        {
            cout << name << ":\n";
            for (int i = 0; i < rows; ++i)
            {
                for (int j = 0; j < cols; ++j)
                    cout << *(*(data + i) + j) << "\t";
                cout << "\n";
            }
        }
};

int main()
{
    Matrix2D a(2, 3);
    int value = 1;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 3; ++j)
            a.set(i, j, value++);          // a = [1 2 3; 4 5 6]

    Matrix2D b = a;                        // copy constructor (deep copy)
    b.set(0, 0, 99);                       // modify b only

    a.print("a");
    b.print("b");
    cout << "a(0,0) = " << a.get(0, 0) << ", b(0,0) = " << b.get(0, 0) << "\n";
    return 0;
}