#include <algorithm>
#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

class Fraction 
{
    private: 
        int numerator, denominator;                 // invariant: den > 0, always in lowest terms
        void reduce()
        {
            if (denominator < 0) 
            {          // move the sign to the numerator
                numerator = -numerator;
                denominator = -denominator;
            }
            int g = gcd(numerator, denominator);  // greatest common divisor, needs <numeric>
            numerator /= g;
            denominator /= g;
        }

    public:
        Fraction(int n = 0, int d = 1) : numerator(n), denominator(d) 
        {
            if (d == 0) throw invalid_argument("denominator = 0");
            reduce();
        }

        int getNum() const { return numerator; }    // return the numerator
        int getDen() const { return denominator; }  // return the denominator

        // Compound assignment (members, modify *this)
        Fraction& operator+=(const Fraction& o)
        {
            this->numerator = this->numerator * o.denominator + o.numerator * this->denominator;
            this->denominator = this->denominator * o.denominator;
            reduce();
            return *this;
        }

        Fraction& operator-=(const Fraction& o)
         {
            this->numerator = this->numerator * o.denominator - o.numerator * this->denominator;
            this->denominator = this->denominator * o.denominator;
            reduce();
            return *this;
        }

        Fraction& operator*=(const Fraction& o)
         {
            this->numerator = this->numerator * o.numerator;
            this->denominator = this->denominator * o.denominator;
            reduce();
            return *this;
        }

        Fraction& operator/=(const Fraction& o) 
        {
            if (o.numerator == 0) throw domain_error("divide by zero");
            int n = numerator * o.denominator;    // compute both first
            int d = denominator * o.numerator;    // because o may be *this
            numerator = n;
            denominator = d;
            reduce();
            return *this;
        }

        // Unary
        Fraction operator+() const
        {
            return Fraction(numerator, denominator);
        }

        Fraction operator-() const 
        {
            return Fraction(-numerator, denominator);   // num, den are a's members
        }

        // Increment and decrement by 1
        Fraction& operator++()
        {
            this->numerator = this->numerator + this->denominator;
            return *this;
        }

        Fraction& operator--()                  // --a
        {
            this->numerator = this->numerator - this->denominator;
            return *this;
        }

        Fraction operator++(int) { Fraction old = *this; ++*this; return old; }
        Fraction operator--(int) { Fraction old = *this; --*this; return old; }

        // Conversion to floating point
        explicit operator double() const
        {
            return static_cast<double>(numerator) / denominator;   // returns a double
        }

        friend bool operator==(const Fraction& a, const Fraction& b) 
        {
            return a.numerator == b.numerator && a.denominator == b.denominator;
        }

        friend bool operator<(const Fraction& a, const Fraction& b) 
        {
            return static_cast<long long>(a.numerator) * b.denominator < static_cast<long long>(b.numerator) * a.denominator;
        }

        // Print a fraction.
        // os : the stream we write to (cout, a file, ...)
        // p  : the fraction to print (const: read only)
        friend ostream& operator<<(ostream& os, const Fraction& p) 
        {
            os << p.numerator;            // print the numerator
            if (p.denominator != 1)         // hide the denominator when it is 1
                os << '/' << p.denominator; // print '/' and the denominator
            return os;              // give back the SAME stream, so cout << a << b works
        }

        // Read a fraction typed as n/d.
        // is : the stream we read from (cin, a file, ...)
        // p  : the fraction that receives the value (not const: we change it)

        friend istream& operator>>(istream& is, Fraction& p) 
        {
            int n, d;               // temporary numerator and denominator
            char slash;             // stores the separator character

            if (is >> n >> slash >> d   // 1. did all three reads succeed?
                && slash == '/'         // 2. is the separator really '/'?
                && d != 0)              // 3. is the denominator valid?
                p = Fraction(n, d);     // all good: update p
            else
                is.setstate(ios::failbit); // bad input: turn on the "failed" flag

            return is;              // give back the SAME stream, so cin >> a >> b
                                    // and if (cin >> a) work
        }
};

Fraction operator+(Fraction a, const Fraction& b);
Fraction operator-(Fraction a, const Fraction& b);
Fraction operator*(Fraction a, const Fraction& b);
Fraction operator/(Fraction a, const Fraction& b);
bool operator!=(const Fraction& a, const Fraction& b);
bool operator>(const Fraction& a, const Fraction& b);
bool operator<=(const Fraction& a, const Fraction& b);
bool operator>=(const Fraction& a, const Fraction& b);

// Arithmetic (non-members, built on compound assignment)
Fraction operator+(Fraction a, const Fraction& b) 
{
    a += b;      // a is a copy, so the original is unchanged
    return a;
}

Fraction operator-(Fraction a, const Fraction& b) 
{
    a -= b;
    return a;
}

Fraction operator*(Fraction a, const Fraction& b)
{
    a *= b;
    return a;
}

Fraction operator/(Fraction a, const Fraction& b)
{
    a /= b;
    return a;
}

// Comparisons derived from == and <
bool operator!=(const Fraction& a, const Fraction& b) { return !(a == b); }
bool operator>(const Fraction& a, const Fraction& b)  { return b < a; }
bool operator<=(const Fraction& a, const Fraction& b) { return !(b < a); }
bool operator>=(const Fraction& a, const Fraction& b) { return !(a < b); }

int main() 
{
    cout << boolalpha;
    Fraction a(3, 4), b(1, 4);

    // Exercise 1
    cout << "a - b = " << a - b << "\n";          // 1/2
    cout << "1 - b = " << 1 - b << "\n";          // 3/4
    cout << "a = " << a << "\n";                  // 3/4 (unchanged)
    a -= b;
    cout << "a -= b -> " << a << "\n";            // 1/2
    a -= a;
    cout << "a -= a -> " << a << "\n";            // 0

    // Exercise 2
    Fraction x(1, 2), y(2, 4), z(1, 3);
    cout << (x <= y) << " " << (x >= y) << "\n";  // true true
    cout << (z <= x) << " " << (z >= x) << "\n";  // true false

    // Exercise 3
    vector<Fraction> v{Fraction(1, 2), Fraction(1, 5), Fraction(3, 4)};
    sort(v.begin(), v.end());
    for (const Fraction& p : v)                          // 1/5 1/2 3/4
        cout << p.getNum() << "/" << p.getDen() << " ";
    Fraction h(1, 2);
    cout << (h > h) << (h >= h) << (h <= h);   // expected: 011
    cout << "\n";
}