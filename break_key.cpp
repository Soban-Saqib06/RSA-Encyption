#include <iostream>
#include <iomanip>
#include <string>
#include "rsa.h"

using namespace std;

typedef unsigned long long uint64;

int main()
{
    uint64 n = 1000036000099;
    uint64 e = 65537;
    string CipherText = "0614157364221 0502078796304 0031583460315";

    uint64 p = 2;
    uint64 q = 1;
    while (n % p != 0)
    {
        p++;
    }
    q = n / p;

    uint64 Phi = (p - 1) * (q - 1);
    uint64 PrivKey = mod_inverse(e, Phi);

    string Decrypted = decrypt_text(CipherText, n, PrivKey);

    cout << "p: " << p << endl;
    cout << "q: " << q << endl;
    cout << "Private Key: " << PrivKey << endl;
    cout << "Decrypted Message: " << Decrypted << endl;

}