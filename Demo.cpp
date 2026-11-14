#include <iostream>
#include <iomanip>
#include <string>
#include "rsa.h"

using namespace std;

typedef unsigned long long uint64;

string GetPlainText(const std::string &text, uint64 n, uint64 e)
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

        Result.append(to_string(M));
        Result.push_back(' ');
    }   
    return Result;
}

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
    string Message;
    cout << "Type Secret Message: ";
    cin.ignore();
    getline(cin, Message);

    string UppercaseLetters;
    for (unsigned char c : Message) // this is part of the Encrypt_text function
    {
        if (isalpha(c))
        {
            UppercaseLetters += toupper(c);
        }
    }

    cout << "Cleaned: " << UppercaseLetters << endl;




    string Encrypted;
    string PlainText;
    try
    {
        Encrypted = encrypt_text(Message, n, e);
        PlainText = GetPlainText(Message,n,e);
    }
    catch (const std::invalid_argument &ex)
    {
        cout << "Error: " << ex.what() << endl;
        goto MESSAGEINPUT;
    }

    cout << "PlainText blocks: " << PlainText << endl;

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