// 1. Viết lớp Diem có x, y và toán tử operator- trả về hiệu hai điểm.
// 2. Gọi toán tử theo hai cách: p - q và p.operator-(q); in kết quả để so sánh.
// 3. Cho biết các toán tử sau có nạp chồng được không: +=, ::, [], ?:, <<.

#include <iostream>
using namespace std;

class Point
{
    int x, y;

    public:
        Point (int lhs, int rhs) : x(lhs), y(rhs)
        { }
        Point operator- (const Point& o)
        {
            return { x - o.x, y - o.y};
        }
};

int main ()
{
    Point A (3, 4);
    Point B (9, 14);
    Point C = B - A;
    return 0;
}