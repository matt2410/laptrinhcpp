#include <iostream>

using namespace std;

void print (int **ptr_arr, int *data, int rows)
{
    for (int **p = ptr_arr; p < ptr_arr + rows; p++)
    {
        int *begin = *p;
        int *end = begin + *(data + (p - ptr_arr)) - 1;

        bool is_symmetric = true;

        while (begin < end)
        {
            if (*begin++ != *end--)
            {
                is_symmetric = false;
                break;
            }
        }

        if (is_symmetric)
            cout << "YES" << endl;
        else
            cout << "NO" << endl;
    }
}

void free_memory (int** ptr_arr, int rows)
{
    for (int i = 0; i < rows; i++)
        delete[] *(ptr_arr + i);
    delete[] ptr_arr;
}

int main ()
{
    int rows = 0;
    do 
    {
        cout << "Enter the number of test cases (1-100): ";
        cin >> rows;
        if (rows < 1 || rows > 100)
            cout << "Invalid input. Please enter a number between 1 and 100." << endl;
    } while (rows < 1 || rows > 100);

    int* data = new int[rows];
    int** ptr_arr = new int*[rows];

    for (int** p = ptr_arr; p < ptr_arr + rows; p++)
    {
        int cols = 0;
        cout << "Enter the number of elements (1-100): ";
        cin >> cols;

        *(data + (p - ptr_arr)) = cols;
        *p = new int[cols]{0};

        for (int j = 0; j < cols; j++)
        {
            cout << "Enter element " << j + 1 << " : ";
            cin >> *(*(p) + j);
        }
    }
    
    print(ptr_arr, data, rows);

    free_memory(ptr_arr, rows);
    delete[] data;

    return 0;
}