// 1. Viết lớp NhanVienFullTime kế thừa NhanVien, thêm heSo; tinhLuong() = luongCoBan * heSo.
// 2. Chuyển ten, luongCoBan sang private: dòng nào trong lớp con báo lỗi? Sửa bằng cách nào?
// 3. Viết class X : NhanVien {}; (không ghi public). Trong main gọi x.gioiThieu() được không? Vì sao?

#include <iostream>
#include <numeric>
using namespace std;
// private - chỉ nội bộ hàm được dùng và hàm bạn
// protected - chỉ nội bộ và lớp con được dùng
// public - ở đâu cũng được dùng
class NhanVien
{
protected:
    std::string ten;
    int luongCoBan; // lớp con dùng được
public:
    NhanVien(std::string t, int l) : ten(t), luongCoBan(l) {}
    void gioiThieu() const { std::cout << "Toi la " << ten << "\n"; }
};

class NhanVienPartTime : public NhanVien
{              // kế thừa public
    int soGio; // thuộc tính riêng
public:
    NhanVienPartTime(std::string t, int l, int g) : NhanVien(t, l)
    {
        soGio = g;
    }
    int tinhLuong() const { return luongCoBan * soGio; }
};

int main()
{
    NhanVienPartTime an("An", 50000, 20);
    an.gioiThieu();                                   // hàm của lớp cha
    std::cout << "Luong: " << an.tinhLuong() << "\n"; // hàm của lớp con
}