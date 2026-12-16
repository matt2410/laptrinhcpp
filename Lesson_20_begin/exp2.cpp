#include <iostream>
#include <algorithm>
#define SIZE_ARRAY(a) sizeof(a)/sizeof(a[0])

using namespace std;
using comparison = bool (*)(int, int);

bool sortAscending(int a, int b)
{
    return a > b;
}

bool sortDescending(int a, int b)
{
    return a < b;
}

void bubbleSort (int *arr, int size, comparison cmp)
{
    for (int i = 0; i < size -1; ++i)
    {
        for (int j = 0; j < size - 1 - i; ++j)
        {
            if (cmp(*(arr + j), *(arr + j + 1)))
            {
                swap(*(arr + j), *(arr + j + 1));
            }
        }
    }
}

void push (int *&arr, int &size, int value)
{
    int *next = new int[size + 1]{};
    for (int i = 0; i < size; ++i)
    {
        *(next + i) = *(arr + i);
    }
    *(next + size) = value;
    delete[] arr;
    arr = next;
    ++size;
}

int main()
{
    int size;
    int *a = new int[10]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    size = 10;
    push(a, size, 99);
    
    for (int i = 0; i < size; ++i)
        cout << *(a + i) << " ";
    cout << endl;
    delete[] a;
}

