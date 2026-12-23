#include <iostream>
using namespace std;
class Matrix
{
    private:
        int rows, cols;
        int* data;

    public:
        Matrix (int r, int c) : rows(r), cols(c)
        {
            data = new int [rows * cols]{0};
        }

        Matrix (const Matrix& o) : data(nullptr), rows(o.rows), cols(o.cols)
        {
            if (rows > 0 && cols > 0)
            {
                data = new int[rows * cols]{};
            }
            for (int i = 0; i < rows * cols; ++i)
            {
                *(data + i) = *(o.data + i);
            }
        }

        Matrix& operator= (const Matrix& o) 
        {
            if (this == &o) return *this;
            int* fresh = (o.rows > 0 && o.cols > 0) ? new int[o.rows * o.cols] : nullptr;
            for (int i = 0; i < rows * cols; ++i)
            {
                *(fresh + i) = *(o.data + i);
            }
            delete[] data;                                // 3. free the old array
            data = fresh;
            rows = o.rows;
            cols = o.cols;
            return *this;        
        }

        Matrix (Matrix&& o) noexcept
        : data(o.data), rows(o.rows), cols(o.cols)
        {
            o.data = nullptr;
            o.rows = 0;
            o.cols = 0;   
        }

        Matrix& operator= (Matrix&& o) noexcept
        {
            if (this != &o)
            {
                delete[] data;                // free my old array
                data = o.data;                // take the source's array
                rows = o.rows;
                cols = o.cols;
                o.data = nullptr;             // empty the source
                o.rows = 0;
                o.cols = 0;
            }
            return *this;
        }

        int getRows () const
        {
            return rows;
        }
        int getCols () const
        {
            return cols;
        } 

        Matrix operator+ (const Matrix b) const
        {
            for (int i = 0; i < b.rows * b.cols; ++i)
                *(b.data + i) = *(b.data + i) + *(data + i);
            return b;
        }

        Matrix operator* (const Matrix& o) const
        {
            Matrix res(rows, o.cols);
            if (rows == o.cols && cols == o.rows)
            {
                for (int i = 0; i < rows; ++i)
                {
                    for (int j = 0; j < o.cols; ++j)
                    {
                        *(res.data + i * rows + j) = 0;
                        for (int k = 0; k < cols; ++k)
                        {
                            *(res.data + i * o.cols + j) += *(data + i * rows + k) * *(o.data + k * o.rows + j);
                        }
                    }
                }
            }
            return res;
        }

        ~Matrix()
        {
            delete[] data;
        }
};