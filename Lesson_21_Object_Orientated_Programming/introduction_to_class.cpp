// 1. Thêm thuộc tính tuoi vào lớp SinhVien; setter chỉ nhận giá trị từ 16 đến 100
// 2. Viết getter cho tuoi, thử gán 150 và kiểm tra kết quả
// 3. Chọn một thuộc tính trong lớp của bạn và giải thích vì sao có hoặc không cần setter

#include <iostream>

using namespace std;

class SinhVien
{
    private:
        int tuoi;
        string ten, truong = "SIT";
    
    public:
        void setTuoi (int tuoi)
        {
            if (tuoi < 16 || tuoi > 100)
            {
                cout << "Khong hop le" << endl;
                return;
            }

            this->tuoi = tuoi;
        }

        int getTuoi ()
        {
            return tuoi;
        }
};

class SachThuVien
{
    private:
        string tenSach;
        string tacGia;
        int soTrang;

    public:
        SachThuVien()
        {
            tenSach = "Not available";
            tacGia = "Not available";
            soTrang = 0;
        }

        SachThuVien(string tenSach, string tacGia, int soTrang)
        {
            this->tenSach = tenSach;
            this->tacGia = tacGia;
            this->soTrang = soTrang;
        }

        void inThongTin()
        {
            cout << "Ten sach: " << tenSach << endl;
            cout << "Tac gia: " << tacGia << endl;
            cout << "So trang: " << soTrang << endl;
        }
};

int main()
{
    SachThuVien sach1 ("The alchemist", "Paulo Coelho", 208);
    SachThuVien sach2 ("No title", "No author", 0);
    SachThuVien sach3 ("Another book", "Another author", 300);

    sach1.inThongTin();
    sach2.inThongTin();
    sach3.inThongTin();
    return 0;
}
