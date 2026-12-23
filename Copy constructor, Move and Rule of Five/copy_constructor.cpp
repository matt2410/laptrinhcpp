// 1. Viết copy constructor cho lớp SinhVien có thuộc tính char* hoTen (cấp phát và sao chép chuỗi).
// 2. Chỉ ra dòng gây lỗi khi dùng copy mặc định cho lớp có con trỏ, và giải thích vì sao.
// 3. Copy một đối tượng, sửa bản sao, in cả hai để chứng minh hai đối tượng độc lập.

#include <iostream>

using namespace std;

class Student
{
    private:
        char* name;
        int n;
    
    public:
        Student (char* ptr_char, int size) : name(new char[size]()), n(size) { name = ptr_char; }
        Student (const Student& other) : name(new char[other.n]), n(other.n) 
        {   
            for (int i = 0; *(other.name + i); ++i)
                *(name + i) = *(other.name + i);
            *(name + n) = '\0';
            cout << "[copy constructor]\n";
        }
        ~Student() 
        { 
            delete[] name; 
        }
};


int main ()
{
    char* n = "Louis";
    Student a(n, (int)sizeof(n));
    return 0;
}