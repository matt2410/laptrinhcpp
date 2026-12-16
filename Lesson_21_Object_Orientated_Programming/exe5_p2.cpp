#include <iostream>
#include <string>
using namespace std;

class SinhVien {
private:
    string ten;

public:
    void setTen(string ten) 
    {
        if (!ten.empty()) 
        {
            this->ten = ten;
        }
    }

    string getTen() {
        return this->ten;
    }
};

int main() {
    SinhVien sv;

    sv.setTen("Nguyen Van An");
    cout << sv.getTen() << endl;

    sv.setTen("");
    cout << sv.getTen() << endl;

    return 0;
}