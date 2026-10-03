#include<iostream>
#include<cmath>
using namespace std;

long long karatsuba(long long x, long long y)
{
    // Base case
    if (x < 10 || y < 10)
        return x * y;

    // Number of digits
    int n = max(to_string(x).length(), to_string(y).length());

    int m = n / 2;

    long long power = pow(10, m);

    // Split x
    long long x1 = x / power;
    long long x0 = x % power;

    long long y1 = y / power;
    long long y0 = y % power;

    long long z2 = karatsuba(x1, y1);
    long long z0 = karatsuba(x0, y0);
    long long z1 = karatsuba(x1 + x0, y1 + y0);

    long long middle = z1 - z2 - z0;

    return z2 * power * power + middle * power + z0;
}

int main()
{
    long long x, y;

    cout << "Enter two numbers: ";
    cin >> x >> y;

    cout << "Product = " << karatsuba(x, y);
}