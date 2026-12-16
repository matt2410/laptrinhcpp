
/*
1. COMPILATION COMMAND

Compile the program using the following command:

g++ -std=c++17 -pedantic-errors -Wall -Wextra -Werror \
    -Weffc++ -Wshadow -Wconversion -Wsign-conversion -Wsign-promo \
    -Wold-style-cast -Wuseless-cast -Wcast-align -Wcast-qual \
    -Wctor-dtor-privacy -Wnon-virtual-dtor -Woverloaded-virtual \
    -Wnull-dereference -Wdouble-promotion -Wfloat-equal -Wformat=2 \
    -Wundef -Wredundant-decls -Wmissing-include-dirs \
    -Wswitch-default -Wswitch-enum -Wimplicit-fallthrough \
    -Wmisleading-indentation -Wduplicated-cond -Wduplicated-branches \
    -Wlogical-op -Wpointer-arith -Wwrite-strings -Winit-self \
    -Wstrict-null-sentinel -Wdisabled-optimization \
    -Wzero-as-null-pointer-constant \
    Practice_1.cpp -o student.out

2. VALID INPUT TEST CASES

TEST 01: A single student with a high GPA.
Command:
./student.out 2604122 "John Smith" 8.5


TEST 02: Multiple students with different GPA values.
Command:
./student.out 2604122 "John Smith" 8.5 2604123 "Emily Brown" 7.2 2604124 "Michael Wilson" 5.5 2604125 "Sophia Taylor" 3.8


TEST 03: Test all GPA classification boundaries (8.0, 6.5, 5.0).
Command:
./student.out 2604126 "James Anderson" 8.0 2604127 "Olivia Thomas" 6.5 2604128 "William Jackson" 5.0 2604129 "Ava White" 4.99


TEST 04: Test the minimum and maximum valid GPA values (0 and 10).
Command:
./student.out 2604130 "Benjamin Harris" 0 2604131 "Charlotte Martin" 10


TEST 05: Test GPA values with decimal places.
Command:
./student.out 2604132 "Henry Thompson" 9.75 2604133 "Amelia Garcia" 8.25 2604134 "Lucas Martinez" 6.85 2604135 "Mia Robinson" 5.25


TEST 06: Test a large number of students (8 students).
Command:
./student.out 2604140 "Noah Davis" 9.8 2604141 "Isabella Moore" 7.6 2604142 "Ethan Clark" 6.2 2604143 "Evelyn Lewis" 4.5 2604144 "Alexander Young" 8.0 2604145 "Harper Hall" 5.0 2604146 "Daniel Allen" 3.2 2604147 "Ella King" 9.1


3. INVALID ARGUMENT COUNT TEST CASES

TEST 07: No command-line arguments.
Command:
./student.out

TEST 08: Missing GPA for the first student.
Command:
./student.out 2604122 "John Smith"

TEST 09: Missing information for the second student.
Command:
./student.out 2604122 "John Smith" 8.5 2604123 "Emily Brown"

TEST 10: Invalid argument count (not divisible into groups of three).
Command:
./student.out 2604122 8.5

Expected result: Display the usage message.
*/

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

void print_header();

void print_header()
{
    cout << "| " << "STUDENT ID |          FULL NAME           |  GPA  |  CLASSIFICATION  |" << '\n';
    cout << "|" << string(70, '-') << '|' << '\n';
}

enum Classification
{
    POOR,
    AVERAGE,
    GOOD,
    EXCELLENT,
    CLASSIFICATION_COUNT,
};

const char* ranking [CLASSIFICATION_COUNT] = {"FAIL", "Pass", "Credit", "High distinction"};

class Student
{
    private:
        string studentID = "N/A";
        string name = "N/A";
        double average_grade;
        static int num;
        Classification c;

    public:
        Student() : average_grade(0), c(POOR)
        {
            ++num;
        }

        Student (string ID, string IN, double gpa) : studentID(ID), name(IN), average_grade(0), c(POOR)
        {
            setAverageGrade(gpa);
            ++num;
        }

        ~Student () { --num; }

        void setAverageGrade(double gpa)
        {
            if (gpa >= 0 && gpa <= 10)
            {
                average_grade = gpa;

                if (gpa >= 8)
                {
                    c = EXCELLENT;
                }
                else if (gpa >= 6.5)
                {
                    c = GOOD;
                }
                else if (gpa >= 5)
                {
                    c = AVERAGE;
                }
                else
                {
                    c = POOR;
                }
            }
        }

        const char* xepLoai () const
        {
            return ranking[c];
        }

        static int getNum ()
        {
            return num;
        }

        void print_table() const
        {
            cout << "| " << left
                << setw(10) << studentID << " | "
                << setw(28) << name  << " | "
                << left << fixed << setprecision(2)
                << setw(5) << average_grade
                << " | "
                << left << setw(16) << ranking[c] << " |"
                << '\n';
        }
};
int Student::num = 0;

int main(int argc, char* argv[])
{
    if (argc < 4 || (argc - 1) % 3 != 0)
    {
        cerr << "Usage: " << argv[0]
             << " <StudentID> <Name> <GPA> ..."
             << '\n';
        return 1;
    }

    int n = (argc - 1) / 3;
    print_header();
    for (int i = 0; i < n; i++)
    {
        int index = 1 + i * 3;
        string ID = argv[index];
        string name = argv[index + 1];
        double gpa = stod(argv[index + 2]);
        Student s(ID, name, gpa);
        s.print_table();
    }

    return 0;
}