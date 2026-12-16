// 1. Viết lớp DanhSachSo có con trỏ int* và destructor giải phóng bộ nhớ
// 2. Trong main, tạo một đối tượng cục bộ và một đối tượng bằng new; in thông báo trong destructor
// 3. Chạy với -fsanitize=address, xoá destructor, ghi lại báo cáo rò rỉ rồi khôi phục

#include <iostream>

using namespace std;

class DanhSachSo
{
    private:
        int* data;
        size_t size;
    
    public:
        DanhSachSo (int n) : size((size_t)n), data (new int [size]) {}
        ~DanhSachSo () { delete[] data; }
};

int main ()
{
    DanhSachSo a {10};
    DanhSachSo* p = new DanhSachSo(10);

    delete p;
    return 0;
}