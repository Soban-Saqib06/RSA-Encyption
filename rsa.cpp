#include <iostream>
#include "rsa.h"

using namespace std;

uint64 mul_mod(uint64 a, uint64 b, uint64 m) // b0
{
    a = a % m;
    b = b % m;
    uint64 result = 0;
    while (b > 0)
    {
        if (b % 2 == 1)
        {
            result = (result + a) % m;
        }
        a = (a + a) % m;
        b = b / 2;
    }
    return result;
}

uint64 mod_exp(uint64 b, uint64 n, uint64 m) // B1
{
    uint64 x = 1 % m;
    uint64 power = b % m;
    while (n > 0)
    {
        if (n % 2 == 1)
        {
            x = mul_mod(x,power,m);
        }
        power = mul_mod(power,power,m);
        n = n / 2;
    }
    return x;
}



int main()
{
    uint a = 0, b = 8, m = 5;
    uint result = mul_mod(a, b, m);

    cout << result << endl;
}