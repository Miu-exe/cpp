#include <iostream>
using namespace std;

int sumdiv(int n) {
    int s = 0;
    for (int d = 1; d <= a / d; d++)      // same as d*d <= a, but no overflow
        if (a % d == 0)
        {
            s += d;                        // the small divisor
            if (d != a / d)
                s += a / d;                // its pair (the large divisor)
        }
    return s;
}