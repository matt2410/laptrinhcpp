// Bài 3 · Đếm phần tử theo điều kiện

// Viết một hàm dem dùng chung để đếm số phần tử trong mảng thỏa mãn một điều kiện bất kỳ.

// Tạo hai hàm laChan và laDuong cùng có kiểu bool(int).
// Khai báo kiểu DieuKien là con trỏ tới hàm nhận một int và trả về bool.
// Viết dem(const int a[], int n, DieuKien dk) trả về số phần tử x làm cho dk(x) đúng.
// Thử với mảng {4, -1, 0, 7, -2}: truyền laChan thì được 3 (gồm 4, 0, -2); truyền laDuong thì được 2 (gồm 4, 7).
// Kiểm tra với mảng rỗng (n = 0 thì kết quả là 0). Sau đó thêm một điều kiện mới, ví dụ lonHon5, mà không sửa hàm dem.

#include <iostream>
using namespace std;