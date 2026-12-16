// 1. Viết hai constructor cho lớp HinhChuNhat: mặc định (1 x 1) và có tham số (dai, rong)
// 2. Dùng initializer list cho cả hai, tạo đối tượng và in diện tích
// 3. Thử khai báo HinhChuNhat h(); và giải thích vì sao không tạo đối tượng

#include <iostream>

using namespace std;

class Rectangle
{
    private:
        double width = 1;
        double height = 1;
    
    public:
        Rectangle (double w, double h) : width(w), height(h)
        {

        }  

        void print_area ()
        {
            cout << "The area is: " << width * height << endl;
        }
};

int main ()
{
    Rectangle h1(5, 3);
    Rectangle h2{6, 4};
    h1.print_area();
    h2.print_area();
    return 0;
}