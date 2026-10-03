#include <iostream>
#include <string>
#include <algorithm>
using namespace std;


// Remove leading zeroes from a binary string
string removeLeadingZeroes(string s)
{
    int i = 0;

    while (i < s.length() - 1 && s[i] == '0')
        i++;

    return s.substr(i);
}


// Add two binary strings
string addBinary(string a, string b)
{
    string result = "";

    int i = a.length() - 1;
    int j = b.length() - 1;

    int carry = 0;

    while (i >= 0 || j >= 0 || carry)
    {
        int sum = carry;

        // Add bit from first number
        if (i >= 0)
            sum += a[i--] - '0';

        // Add bit from second number
        if (j >= 0)
            sum += b[j--] - '0';

        // Store the current bit
        result.push_back((sum % 2) + '0');

        // Calculate carry
        carry = sum / 2;
    }

    // Result was generated from right to left
    reverse(result.begin(), result.end());

    return removeLeadingZeroes(result);
}


// Subtract binary string b from a
// Assumption: a >= b
string subtractBinary(string a, string b)
{
    int i = a.length() - 1;
    int j = b.length() - 1;

    int borrow = 0;

    string result = "";

    while (i >= 0)
    {
        int bitA = (a[i] - '0') - borrow;

        int bitB = 0;

        if (j >= 0)
            bitB = b[j] - '0';

        // If subtraction requires borrowing
        if (bitA < bitB)
        {
            bitA += 2;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        result.push_back((bitA - bitB) + '0');

        i--;
        j--;
    }

    // Reverse because calculation was done from right to left
    reverse(result.begin(), result.end());

    return removeLeadingZeroes(result);
}


// Left shift a binary number
// Appending k zeroes means multiplying by 2^k
string shiftLeft(string s, int k)
{
    if (s == "0")
        return "0";

    return s + string(k, '0');
}


// Karatsuba multiplication for binary strings
// Uses only 3 recursive multiplications
string karatsubaBinary(string x, string y)
{
    // Remove unnecessary leading zeroes
    x = removeLeadingZeroes(x);
    y = removeLeadingZeroes(y);

    // Base case
    if (x == "0" || y == "0")
        return "0";

    // If both numbers contain one bit
    if (x.length() == 1 && y.length() == 1)
    {
        if (x == "1" && y == "1")
            return "1";

        return "0";
    }

    // Make both strings the same length
    int n = max(x.length(), y.length());

    // Make length even so that it can be divided equally
    if (n % 2 != 0)
        n++;

    // Add zeroes to the beginning
    x = string(n - x.length(), '0') + x;
    y = string(n - y.length(), '0') + y;

    // Divide into two halves
    int m = n / 2;

    // x = x1 * 2^m + x0
    string x1 = x.substr(0, m);
    string x0 = x.substr(m);

    // y = y1 * 2^m + y0
    string y1 = y.substr(0, m);
    string y0 = y.substr(m);


    // --------------------------------
    // Three recursive multiplications
    // --------------------------------

    // First multiplication
    // z2 = x1 * y1
    string z2 = karatsubaBinary(x1, y1);

    // Second multiplication
    // z0 = x0 * y0
    string z0 = karatsubaBinary(x0, y0);

    // Third multiplication
    // z1 = (x1 + x0) * (y1 + y0)
    string xSum = addBinary(x1, x0);
    string ySum = addBinary(y1, y0);

    string z1 = karatsubaBinary(xSum, ySum);


    // Calculate middle term
    // middle = z1 - z2 - z0
    string middle = subtractBinary(
                        subtractBinary(z1, z2),
                        z0
                    );


    // --------------------------------
    // Combine the three parts
    // --------------------------------

    // z2 * 2^(2m)
    string part1 = shiftLeft(z2, 2 * m);

    // middle * 2^m
    string part2 = shiftLeft(middle, m);

    // Final result:
    // z2 * 2^(2m) + middle * 2^m + z0
    return addBinary(
                addBinary(part1, part2),
                z0
           );
}


int main()
{
    string x, y;

    cout << "Enter first binary number: ";
    cin >> x;

    cout << "Enter second binary number: ";
    cin >> y;

    cout << "Product = "
         << karatsubaBinary(x, y)
         << endl;

    return 0;
}