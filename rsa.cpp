#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

typedef unsigned long long uint64;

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
            x = mul_mod(x, power, m);
        }
        power = mul_mod(power, power, m);
        n = n / 2;
    }
    return x;
}

uint64 gcd(uint64 a, uint64 b)
{
    if (!b)
        return a;

    int x = max(a, b);
    int m = min(a, b);

    return gcd(m, (x % m));
}

long long extended_gcdd(uint64 a, uint64 b, long long int &s, long long int &t)
{
    vector<long long int> quotients;

    long long r0 = a, r1 = b;
    while (r1 != 0)
    {
        quotients.push_back(r0 / r1);
        long long temp = r0;
        r0 = r1;
        r1 = temp % r1;
    }

    s = 1;
    t = 0;

    for (int i = quotients.size() - 1; i >= 0; i--)
    {
        long long temp = s;
        s = t;
        t = temp - (quotients[i] * t);
    }

    return r0;
}

long long mod_inverse(uint64 a, uint64 m)
{
    long long s, t;
    long long gcd = extended_gcdd(a, m, s, t);

    if (gcd != 1)
        throw invalid_argument("Invalid Arguments, No Inverse Possible");

    s = s % ((long long)m);
    if (s < 0)
    {
        s += m;
    }

    return s;
}

bool is_prime(uint64 n)
{
    if (n < 2)
        return false;
    for (uint64 i = 2; i < n / i; i++)
    {
        if (!(n % i))
            return false;
    }
    return true;
}

void generate_keys(uint64 p, uint64 q, uint64 e, uint64 &n, uint64 &d)
{
    if (!is_prime(p) || !is_prime(q))
        throw invalid_argument("P and Q are not prime!");
    if (p == q)
        throw invalid_argument("P and Q cannot Be Equal!");

    uint64 phi = (p - 1) * (q - 1);
    if (e <= 1 || e >= phi || gcd(e, phi) != 1)
    {
        throw invalid_argument("\"e\" is not acceptable!");
    }

    n = p * q;
    d = mod_inverse(e, phi);
}

uint64 encrypt(uint64 M, uint64 n, uint64 e)
{
    if (M >= n)
        throw invalid_argument("M cannot be greater than n!");
    return mod_exp(M, e, n);
}

uint64 decrypt(uint64 C, uint64 n, uint64 d)
{
    if (C >= n)
        throw invalid_argument("C cannot be greater than n!");
    return mod_exp(C, d, n);
}

int block_size(uint64 n) // B8
{
    uint64 z = 25;
    int k = 0;
    while (z < n && k < 9)
    {
        z = (z * 100) + 25;
        k += 1;
    }
    if (k <= 0)
    {
        throw invalid_argument("n is too small.");
    }
    return k;
}

std::string encrypt_text(const std::string &text, uint64 n, uint64 e) // B8
{
    string UppercaseLetters;
    for (unsigned char c : text)
    {
        if (isalpha(c))
        {
            UppercaseLetters += toupper(c);
        }
    }

    int k = block_size(n);
    int length = UppercaseLetters.length();
    while (length % k != 0)
    {
        UppercaseLetters.push_back('X');
        length = UppercaseLetters.length();
    }

    string Result;
    for (int i = 0; i < UppercaseLetters.length(); i += k)
    {
        string group = UppercaseLetters.substr(i, k);
        long long M = 0;
        for (char c : group)
        {
            M = M * 100 + (c - 'A');
        }

        uint64 C = encrypt(M, n, e);
        string Encrypted = to_string(C);
        while (to_string(n).length() > Encrypted.length())
        {
            Encrypted.insert(0, "0");
        }
        if (i + k < UppercaseLetters.length())
        {
            Encrypted.push_back(' ');
        }
        Result.append(Encrypted);
    }
    return Result;
}

std::string decrypt_text(const std::string &blocks, uint64 n, uint64 d) // B8
{
    int k = block_size(n);
    uint64 num = 0;
    string result = "";
    for (int i = 0; i < blocks.length(); i++)
    {
        if (blocks[i] == 32 || i == blocks.length() - 1)
        {
            if (i == blocks.length() - 1)
                num = (num * 10) + (blocks[i] - '0');

            uint64 M = decrypt(num, n, d);
            string temp = "";
            for (int j = 0; j < k; j++)
            {
                int code = (M % 100);
                if (code > 25)
                    throw invalid_argument("the key is not valid!!");
                char c = (code + 65);
                temp = c + temp;
                M /= 100;
            }
            result += temp;
            num = 0;
            continue;
        }
        num = (num * 10) + (blocks[i] - '0');
    }

    return result;
}

int main()
{

    assert(encrypt_text("STOP", 2537, 13) == "2081 2182");
assert(encrypt_text("Stop!", 2537, 13) == "2081 2182");
assert(encrypt_text("abc", 2537, 13) == "0001 0027"); // padded to ABCX
assert(decrypt_text("0981 0461", 2537, 937) == "HELP");
assert(decrypt_text(encrypt_text("DISCRETE", 2537, 13), 2537, 937) == "DISCRETE");
}