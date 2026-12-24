// Viết Lớp trừu tượng Shape: có 1 thuộc tính là tên, 1 hàm là InTen, có destructor
// viết 2 class là Ba lớp con: Circle (bán kính r), Rectangle (rộng w, cao h), Triangle (ba cạnh a, b, c), 
// viết các hàm tính bán kính, chu vi, in tên cho 3 lớp con

#include <cmath>
#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>

using namespace std;

class Shape
{
    private:
        std::string name;
    public:
    Shape(const string& n) : name(n) {}
    void print_name () const { cout << name << '\n'; }
    virtual double perimeter() const = 0;
    virtual double area() const = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape 
{
    private:
        double radius;

    public:
        Circle(double r, const string& n) : Shape(n), radius(r) {}
        double perimeter() const override { return 2 * acos(-1.0) * radius; }
        double area() const override { return acos(-1.0) * radius * radius; }
};


class Rectangle : public Shape
{
    private:
        double width, height;

    public:
        Rectangle (double w, double h, string n) : width(w), height(h), Shape(n) { }
        double perimeter () const override { return 2 * (width + height); }
        double area () const override { return width * height; }
};

class Triangle : public Shape
{
    private:
        double a, b, c;

    public:
        Triangle (double s1, double s2, double s3, string n) : Shape(n), a(s1), b(s2), c(s3)
        {
            // All sides must be positive
            if (a <= 0 || b <= 0 || c <= 0)
            {
                throw invalid_argument("Triangle sides must be positive");
            }

            // Triangle inequality: the sum of any two sides must exceed the third
            if (a + b <= c || a + c <= b || b + c <= a)
            {
                throw invalid_argument("These sides cannot form a triangle");
            }
        }
        double perimeter () const override { return a + b + c; }
        double area () const override 
        {
            double p = perimeter() / 2.0;
            return sqrt(p * (p - a) * (p - b) * (p - c));
        }
};

int main ()
{
    const int SIZE = 4;
    Shape* shapes[SIZE] =
    {
        new Circle(1, "Circle"),
        new Rectangle(3, 4, "Rectangle"),
        new Triangle(3, 4, 5, "Triangle"),
        new Circle(2, "Big circle")
    };

    cout << fixed << setprecision(2);

    double totalArea = 0.0;
    Shape* largest = shapes[0];

    // Print each shape, add up the areas and track the largest one
    for (int i = 0; i < SIZE; ++i)
    {
        shapes[i]->print_name();
        cout << "  Perimeter: " << shapes[i]->perimeter()
             << ", Area: " << shapes[i]->area() << endl;

        totalArea += shapes[i]->area();

        if (shapes[i]->area() > largest->area())
        {
            largest = shapes[i];
        }
    }

    cout << "Total area: " << totalArea << endl;
    cout << "Largest shape: ";
    largest->print_name();

    // Test an impossible triangle
    try
    {
        Triangle invalid(1, 2, 5, "Invalid triangle");
        cout << "FAIL: invalid sides were accepted" << endl;
    }
    catch (const invalid_argument& e)
    {
        cout << "PASS: " << e.what() << endl;
    }

    // Test a negative side
    try
    {
        Triangle negative(-3, 4, 5, "Negative triangle");
        cout << "FAIL: a negative side was accepted" << endl;
    }
    catch (const invalid_argument& e)
    {
        cout << "PASS: " << e.what() << endl;
    }

    // Free memory
    for (int i = 0; i < SIZE; ++i)
    {
        delete shapes[i];
    }

    return 0;
}