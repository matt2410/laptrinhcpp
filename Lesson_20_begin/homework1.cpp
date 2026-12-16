#include <iostream>

using namespace std;

int Is_prime (int n)
{
    if (n < 2)
        return 0;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0)
            return 0;
    return 1;
}

void print_prime_numbers (int **prime_numbers, int *data, int rows)
{
    cout << "Prime numbers in the array:" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < data[i]; j++)
        {
            if (Is_prime(*(*(prime_numbers + i) + j)))
                cout << *(*(prime_numbers + i) + j) << " ";
        }
        cout << endl;
    }
}

int condition_check (int n)
{
    if (n < 1 || n > 1000)
        return 0;
    return 1;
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
        cout << "Enter the number of rows (1-100): ";
        cin >> rows;
        if (rows < 1 || rows > 100)
            cout << "Invalid input. Please enter a number between 1 and 100." << endl;
    } while (rows < 1 || rows > 100);

    int* data = new int[rows];
    int** ptr_arr = new int*[rows];

    for (int** p = ptr_arr; p < ptr_arr + rows; p++)
    {
        int cols = 0;
        do
        {
            cout << "Enter the number of columns (1-100): ";
            cin >> cols;
            if (cols < 1 || cols > 100)
                cout << "Invalid input. Please enter a number between 1 and 100." << endl;
        } while (cols < 1 || cols > 100);

        *(data + (p - ptr_arr)) = cols;
        *p = new int[cols]{0};

        for (int j = 0; j < cols; j++)
        {
            do
            {
                cout << "Enter element [" << (p - ptr_arr) + 1 << "][" << j + 1 << "] (1-1000): ";
                cin >> *(*p + j);
                if (!condition_check(*(*p + j)))
                    cout << "Invalid input. Please enter a number between 1 and 1000." << endl;
            } while (!condition_check(*(*p + j)));
        }
    }

    print_prime_numbers(ptr_arr, data, rows);
    free_memory(ptr_arr, rows);
    delete[] data;
    return 0;
}