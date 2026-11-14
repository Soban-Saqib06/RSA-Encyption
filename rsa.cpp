#include <iostream>
#include<vector>
#include<cassert>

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
            x = mul_mod(x,power,m);
        }
        power = mul_mod(power,power,m);
        n = n / 2;
    }
    return x;
}

uint64 gcd(uint64 a, uint64 b){
    if(!b) return a;

    int x = max(a, b);
    int m = min(a, b);

    return gcd(m, (x % m));
}

long long extended_gcdd(uint64 a, uint64 b, long long int &s, long long int &t){
    vector<long long int> quotients;

    long long r0 = a, r1 = b;  
    while (r1 != 0)
    {
        quotients.push_back(r0/r1);
        long long temp = r0;
        r0 = r1;
        r1 = temp % r1;
    }

    s= 1;
    t = 0;

    for(int i= quotients.size()-1; i>=0 ; i--){
        long long temp = s;
        s = t;
        t = temp - (quotients[i]*t);
    }

    return r0;
}

long long mod_inverse(uint64 a, uint64 m){
    long long s, t;
    long long gcd = extended_gcdd(a, m, s, t);


    if(gcd != 1) throw invalid_argument("Invalid Arguments, No Inverse Possible");

    s = s % ((long long)m);
    if(s<0){
        s += m;
    }

    return s;
}


bool is_prime(uint64 n){
    if(n <2) return false;
    for(uint64 i=2; i<n/i; i++){
        if(!(n%i)) return false;
    }
    return true;
}



void generate_keys(uint64 p, uint64 q, uint64 e, uint64 &n, uint64 &d){
    if(!is_prime(p) || !is_prime(q)) throw invalid_argument("P and Q are not prime!");
    if(p == q) throw invalid_argument("P and Q cannot Be Equal!");

    uint64 phi = (p-1)*(q-1);
    if(e <= 1
    || e >= phi
    || gcd(e, phi) != 1){
        throw invalid_argument("\"e\" is not acceptable!");
    }

    n = p*q;
    d = mod_inverse(e, phi);

}

uint64 encrypt(uint64 M, uint64 n, uint64 e){
    if(M >= n) throw invalid_argument("M cannot be greater than n!");
    return mod_exp(M , e, n);
}

uint64 decrypt(uint64 C, uint64 n, uint64 d){
    if(C >= n) throw invalid_argument("C cannot be greater than n!");
    return mod_exp(C , d, n);
}

int block_size(uint64 n){
    
};
std::string encrypt_text(const std::string &text, uint64 n, uint64 e); // B8
std::string decrypt_text(const std::string &blocks, uint64 n, uint64 d); // B8


int main()
{
    uint a = 0, b = 8, m = 5;
    uint result = mul_mod(a, b, m);

    cout << result << endl;

    assert(gcd(252, 198) == 18);
    long long s=0, t=0;
    long long g = extended_gcdd(252, 198, s, t);
    cout<<"s : "<<s<<" , t : "<<t<<" , g : "<<g<<endl;

    assert(mod_inverse(3, 7) == 5);
    assert(mod_inverse(101, 4620) == 1601);
    assert(mod_inverse(13, 2436) == 937);

    // Testing B4
    bool threw = false;
    try { mod_inverse(2, 6); }
    catch (const std::invalid_argument &) { threw = true; }
    assert(threw);

    // Testing B5 
    assert(is_prime(2) && is_prime(2539) && is_prime(1000003));
    assert(!is_prime(0) && !is_prime(1) && !is_prime(2537) && !is_prime(561));

    // Testing B6
    uint64 n, d;
    vector<vector<uint64>> B6TestVault = {
        {42,59,13},
        {43,43,13},
        {43,59,2}
    };
    generate_keys(43, 59, 13, n, d);
    assert(n == 2537 && d == 937);
    for(int i=0;i<B6TestVault.size(); i++){
        bool thr = false;
        try {
             generate_keys(
                B6TestVault[i][0],
                B6TestVault[i][1],
                B6TestVault[i][2],
                n,
                d); 
            }
        catch (const std::invalid_argument &) { thr = true; }
        assert(thr);
    }

    // Testing B7
    assert(encrypt(1819, 2537, 13) == 201);
    assert(encrypt(1415, 2537, 13) == 2182);
    assert(decrypt(981, 2537, 937) == 704);
    assert(decrypt(461, 2537, 937) == 1115);


}