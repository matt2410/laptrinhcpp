#include <iostream>
#include <limits>
#include <new>

using namespace std;

bool isPrime(int n)
{
    if (n < 2)
        return false;

    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return false;
    }

    return true;
}

bool readInteger(int &value)
{
    if (cin >> value)
        return true;

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input. Please enter an integer." << endl;
    return false;
}

bool readIntegerInRange(int &value, int minimum, int maximum)
{
    if (!readInteger(value))
        return false;

    if (value < minimum || value > maximum)
    {
        cout << "Invalid input. Please enter a number between "
             << minimum << " and " << maximum << "." << endl;
        return false;
    }

    return true;
}

int main()
{
    int testCount;

    do
    {
        cout << "Enter the number of test cases (1-100): ";
    } while (!readIntegerInRange(testCount, 1, 100));

    for (int test = 0; test < testCount; test++)
    {
        int n;

        do
        {
            cout << "Enter the number of elements (1-100): ";
        } while (!readIntegerInRange(n, 1, 100));

        int *arr = new (nothrow) int[n];

        if (arr == nullptr)
        {
            cout << "Memory allocation failed." << endl;
            return 1;
        }

        for (int i = 0; i < n; i++)
        {
            do
            {
                cout << "Enter element " << i + 1 << " (1-1000): ";
            } while (!readIntegerInRange(arr[i], 1, 1000));
        }

        bool first = true;

        for (int i = 0; i < n; i++)
        {
            if (isPrime(arr[i]))
            {
                if (!first)
                    cout << " ";

                cout << arr[i];
                first = false;
            }
        }

        cout << endl;
        delete[] arr;
    }

    return 0;
}