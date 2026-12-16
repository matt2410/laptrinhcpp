// 1. Viết hàm setTen(string ten) dùng this->ten và kiểm tra chuỗi không rỗng
// 2. Viết lớp BoDem có tang(), giam(), nhan(k) trả về *this, rồi viết một dòng gọi nối tiếp
// 3. Bỏ this trong setTen, quan sát kết quả và giải thích

#include <iostream>

using namespace std;

class BoDem 
{
    int gia = 0;
    public:
        BoDem& tang() { gia++; return *this; }
        BoDem& nhan(int k) { gia *= k; return *this; }
        int xem() const { return gia; }
};

int main ()
{
    BoDem c;
    c.tang().tang().nhan(3);     // gia = 6
    cout << c.xem();
    return 0;
}