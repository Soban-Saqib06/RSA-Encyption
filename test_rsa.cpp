#include <iostream>
#include <cassert>
#include <vector>
#include "rsa.h"

using namespace std;

int main()
{
    uint a = 0, b = 8, m = 5;
    uint result = mul_mod(a, b, m);

    cout << result << endl;

    assert(gcd(252, 198) == 18);
    long long s = 0, t = 0;
    long long g = extended_gcd(252, 198, s, t);
    cout << "s : " << s << " , t : " << t << " , g : " << g << endl;

    assert(mod_inverse(3, 7) == 5);
    assert(mod_inverse(101, 4620) == 1601);
    assert(mod_inverse(13, 2436) == 937);

    // Testing B4
    bool threw = false;
    try
    {
        mod_inverse(2, 6);
    }
    catch (const std::invalid_argument &)
    {
        threw = true;
    }
    assert(threw);

    // Testing B5
    assert(is_prime(2) && is_prime(2539) && is_prime(1000003));
    assert(!is_prime(0) && !is_prime(1) && !is_prime(2537) && !is_prime(561));

    // Testing B6
    uint64 n, d;
    vector<vector<uint64>> B6TestVault = {
        {42, 59, 13},
        {43, 43, 13},
        {43, 59, 2}};
    generate_keys(43, 59, 13, n, d);
    assert(n == 2537 && d == 937);
    for (int i = 0; i < B6TestVault.size(); i++)
    {
        bool thr = false;
        try
        {
            generate_keys(
                B6TestVault[i][0],
                B6TestVault[i][1],
                B6TestVault[i][2],
                n,
                d);
        }
        catch (const std::invalid_argument &)
        {
            thr = true;
        }
        assert(thr);
    }

    // Testing B7
    assert(encrypt(1819, 2537, 13) == 2081);
    assert(encrypt(1415, 2537, 13) == 2182);
    assert(decrypt(981, 2537, 937) == 704);
    assert(decrypt(461, 2537, 937) == 1115);

    //Testing B8
    assert(encrypt_text("STOP", 2537, 13) == "2081 2182");
    assert(encrypt_text("Stop!", 2537, 13) == "2081 2182");
    assert(encrypt_text("abc", 2537, 13) == "0001 0027"); // padded to ABCX
    assert(decrypt_text("0981 0461", 2537, 937) == "HELP");
    assert(decrypt_text(encrypt_text("DISCRETE", 2537, 13), 2537, 937) == "DISCRETE");

    cout << "All Tests Passed Successfully.\n";
}