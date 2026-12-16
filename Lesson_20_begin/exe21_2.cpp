#include <iostream>
using namespace std;

void freeMatrix(int** matrix, int rows) 
{
    for (int i = 0; i < rows; i++) 
    {
        delete[] matrix[i];
    }
    delete[] matrix;
}

int** chuyenVi (int** matrix, int rows, int cols) 
{
    int** transposed = new int*[cols];
    for (int i = 0; i < cols; i++)
    {
        transposed[i] = new int[rows];
        for (int j = 0; j < rows; j++) 
        {
            transposed[i][j] = matrix[j][i];
        }
    }
    return transposed;
}

int** xoay90 (int** matrix, int rows, int cols) 
{
    int** rotated = new int*[cols];
    for (int i = 0; i < cols; i++) 
    {
        rotated[i] = new int[rows];
        for (int j = 0; j < rows; j++) 
        {
            rotated[i][j] = matrix[rows - j - 1][i];
        }
    }
    return rotated;
}

int main ()
{
    cout << "Enter the number of rows: ";
    int rows;
    cin >> rows;
    cout << "Enter the number of columns: ";
    int cols;
    cin >> cols;

    int** matrix = new int*[rows];
    cout << "Enter the elements of the matrix:\n";
    for (int i = 0; i < rows; i++) 
    {
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; j++) 
        {
            cin >> matrix[i][j];
        }
    }

    cout << "Transposed matrix:\n";
    int** transposed = chuyenVi(matrix, rows, cols);
    for (int i = 0; i < cols; i++) 
    {
        for (int j = 0; j < rows; j++) 
        {
            cout << transposed[i][j] << " ";
        }
        cout << endl;
    }
    freeMatrix(transposed, cols);

    cout << "Rotated matrix (90 degrees clockwise):\n";
    int** rotated = xoay90(matrix, rows, cols);
    for (int i = 0; i < cols; i++) 
    {
        for (int j = 0; j < rows; j++) 
        {
            cout << rotated[i][j] << " ";
        }
        cout << endl;
    }   
    freeMatrix(rotated, cols);
    freeMatrix(matrix, rows);
    return 0;
}