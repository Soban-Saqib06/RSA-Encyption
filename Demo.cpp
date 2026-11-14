#include <iostream>
#include <iomanip>
#include <string>
#include "rsa.h"

using namespace std;

typedef unsigned long long uint64;

int main()
{
INPUT:
    uint64 p, q, e;
    cout << "Enter value for p: ";
    cin >> p;
    cout << "Enter value for q: ";
    cin >> q;
    cout << "Enter value for e: ";
    cin >> e;

    uint64 n, d;
    int k;
    try
    {
        generate_keys(p, q, e, n, d);
        k = block_size(n);
    }
    catch (const std::invalid_argument &ex)
    {
        cout << "Error: " << ex.what() << endl;
        goto INPUT;
    }

    cout << "Public Key: n = " << n << ", e = " << e << endl;
    cout << "Private Key: d = " << d << endl;
    cout << "Block Size: " << k << " letters" << endl;

MESSAGEINPUT:

    cin.clear();
    string Message;
    cout << "Type Secret Message: ";
    getline(cin, Message);

    string UppercaseLetters;
    for (unsigned char c : Message)  //this is part of the Encrypt_text function
    {
        if (isalpha(c))
        {
            UppercaseLetters += toupper(c);
        }
    }

    cout << "Cleaned: " << UppercaseLetters << endl;

    string Encrypted;
    try
    {
        Encrypted = encrypt_text(Message, n, e);
    }
    catch (const std::invalid_argument &ex)
    {
        cout << "Error: " << ex.what() << endl;
        goto MESSAGEINPUT;
    }

    cout << "Ciphertext: " << Encrypted << endl;
    string Decrypted;

    try
    {
        Decrypted = decrypt_text(Encrypted, n, d);
    }
    catch (const std::invalid_argument &ex)
    {
        cout << "Error: " << ex.what() << endl;
        return 1;
    }

    cout << "Decrypted: " << Decrypted << endl;
}