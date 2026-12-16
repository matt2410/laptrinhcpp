// Bài 2: Mảng động — xóa và chèn phần tử
// Viết chương trình quản lý một mảng động cấp phát bằng new, có các chức năng:
// •	Chèn giá trị x vào vị trí pos.
// •	Xóa phần tử tại vị trí pos.
// •	In mảng.
// Yêu cầu: khi kích thước thay đổi, phải cấp phát mảng mới, sao chép dữ liệu, rồi giải phóng mảng cũ bằng delete[]. Không được để rò rỉ bộ nhớ.

#include <iostream>
using namespace std;

int main ()
{
    cout << "Enter the size of the array: ";
    int n = 0;
    cin >> n;
    int* arr = new int[n];
    cout << "Enter the elements of the array: ";
    for (int i = 0; i < n; i++)
    {
        cin >> *(arr + i);
    }
    cout << "Enter the position to insert: ";
    int pos;
    cin >> pos;
    cout << "Enter the value to insert: ";
    int x;
    cin >> x;
    int* newArr = new int[n + 1];

    int index = 0;
    for (; index < pos; index++)
    {
        *(newArr + index) = *(arr + index);
    }
    *(newArr + index) = x;
    for (int i = index + 1; i <= n; i++)
    {
        *(newArr + i) = *(arr + i - 1);
    }

    for (int i = 0; i < n; i++)
    {
        *(arr + i) = *(newArr + i + 1);
    }

    delete[] newArr;

    cout << "Array after insertion: ";
    for (int i = 0; i < n; i++)
    {
        cout << *(arr + i) << " ";
    }
    cout << endl;
    delete[] arr;
    return 0;
}