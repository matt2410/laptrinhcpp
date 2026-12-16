#include "homework5.h"
#include <numeric>

namespace ps 
{
    fraction simplify (fraction p) 
    {
        if (p.denominator < 0) { p.numerator = -p.numerator; p.denominator = -p.denominator; }
        int g = std::gcd(p.numerator, p.denominator);
        return {p.numerator / g, p.denominator / g};
    }
 
    fraction addition(fraction p1, fraction p2) 
    {
        fraction result;
        result.numerator = p1.numerator * p2.denominator + p2.numerator * p1.denominator;
        result.denominator = p1.denominator * p2.denominator;
        return simplify (result);
    }

    fraction subtraction(fraction p1, fraction p2) 
    {
        fraction result;
        result.numerator = p1.numerator * p2.denominator - p2.numerator * p1.denominator;
        result.denominator = p1.denominator * p2.denominator;
        return simplify (result);
    }
}
