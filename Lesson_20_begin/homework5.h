#ifndef HOMEWORK5_H
#define HOMEWORK5_H

namespace ps 
{
    struct fraction 
    {
        int numerator;
        int denominator;
    };

    fraction simplify (fraction p);
    fraction addition (fraction p1, fraction p2);
    fraction subtraction (fraction p1, fraction p2);
}

#endif // HOMEWORK5_H