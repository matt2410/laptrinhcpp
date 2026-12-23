// Viết lớp DynamicArray quản lý mảng số nguyên trên heap, thuộc tính private: int* data, int size
// Viết constructor và đủ năm hàm đặc biệt: copy constructor, copy assignment, move constructor, move assignment, destructor
// Thêm get(i), set(i, v) và getSize()
// Kiểm thử: bản sao độc lập, move làm nguồn rỗng, tự gán an toàn, không rò rỉ bộ nhớ

#include <iostream>
#include <utility>
using namespace std;

class Dynamic_array 
{
    private:
        int* data; 
        int size;

    public:
        explicit Dynamic_array(int n = 0) : data(n > 0 ? new int[n]() : nullptr), size(n > 0 ? n : 0)
        {
            cout << "[constructor]\n";
        }

        int get(int index) const { return data[index]; }
        void set(int index, int v) { data[index] = v; }
        int getSize() const { return size; }

        Dynamic_array(const Dynamic_array& o) : data (o.size ? new int[o.size] : nullptr), size(o.size) 
        {
            for (int i = 0; i < size; ++i) data[i] = o.data[i];
            cout << "[copy constructor]\n";
        }

        Dynamic_array& operator=(const Dynamic_array& o) 
        {
            cout << "[copy assignment]\n";
            if (this == &o) return *this;
            int* moi = o.size ? new int[o.size] : nullptr;
            for (int i = 0; i < o.size; ++i) moi[i] = o.data[i];
            delete[] data; data = moi; size = o.size;
            return *this;
        }

        Dynamic_array(Dynamic_array&& o) noexcept : data(o.data), size(o.size) 
        {
            o.data = nullptr; 
            o.size = 0;
            cout << "[move constructor]\n";
        }

        Dynamic_array& operator=(Dynamic_array&& o) noexcept 
        {
            cout << "[move assignment]\n";
            if (this != &o) 
            {
                delete[] data; 
                data = o.data; 
                size = o.size;
                o.data = nullptr; 
                o.size = 0;
            }
            return *this;
        }

        ~Dynamic_array() { delete[] data; }
};

int main()
{
    Dynamic_array a(3);
    for (int i = 0; i < 3; ++i) a.set(i, i + 1);
    Dynamic_array b = a;
    b.set(0, 99);
    cout << a.get(0) << " " << b.get(0) << "\n";          // 1 99

    Dynamic_array c = std::move(a);
    cout << a.getSize() << " " << c.getSize() << "\n";    // 0 3
    Dynamic_array d(1);
    d = std::move(c);
    cout << c.getSize() << " " << d.getSize() << "\n";    // 0 3

    Dynamic_array& ref = b;
    b = ref;                                              // copy assignment tự gán
    cout << b.get(0) << " " << b.get(2) << "\n";          // vẫn 99 và 3
    return 0;
}