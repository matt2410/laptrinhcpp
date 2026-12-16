/*
1. COMPILE

GCC (Linux / Windows):

g++ -std=c++17 -pedantic-errors -Wall -Wextra -Werror \
    -Weffc++ -Wshadow -Wconversion -Wsign-conversion -Wsign-promo \
    -Wold-style-cast -Wuseless-cast -Wcast-align -Wcast-qual \
    -Wctor-dtor-privacy -Wnon-virtual-dtor -Woverloaded-virtual \
    -Wnull-dereference -Wdouble-promotion -Wfloat-equal -Wformat=2 \
    -Wundef -Wredundant-decls -Wmissing-declarations \
    -Wmissing-include-dirs -Wswitch-default -Wswitch-enum \
    -Wimplicit-fallthrough -Wmisleading-indentation -Wduplicated-cond \
    -Wduplicated-branches -Wlogical-op -Wpointer-arith -Wwrite-strings \
    -Winit-self -Wstrict-null-sentinel -Wdisabled-optimization \
    -Wzero-as-null-pointer-constant \
    -g3 -O0 -fno-omit-frame-pointer -fstack-protector-strong \
    -fsanitize=address,undefined -fno-sanitize-recover=all \
    -D_GLIBCXX_DEBUG \
    main.cpp homework5.cpp -o homework5

Clang (macOS):

clang++ -std=c++17 -pedantic-errors -Weverything -Werror \
    -Wno-c++98-compat -Wno-c++98-compat-pedantic \
    -g3 -O0 -fno-omit-frame-pointer -fstack-protector-strong \
    -fsanitize=address,undefined -fno-sanitize-recover=all \
    main.cpp homework5.cpp -o homework5

2. RUN

Linux / macOS:        ./homework5
Windows PowerShell:   .\homework5.exe
*/

#include "homework5.h"
#include <iostream>

using namespace std;

int main ()
{
    ps::fraction p1, p2, result;
    cout << "Enter the first fraction (numerator denominator): ";
    cin >> p1.numerator >> p1.denominator;
    cout << "Enter the second fraction (numerator denominator): ";
    cin >> p2.numerator >> p2.denominator;
    result = ps::addition(p1, p2);
    cout << "The sum is: " << result.numerator << "/" << result.denominator << endl;
    result = ps::subtraction(p1, p2);
    cout << "The difference is: " << result.numerator << "/" << result.denominator << endl;
    return 0;
}