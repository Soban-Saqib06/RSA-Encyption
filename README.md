# RSA-Encryption

A discrete mathematics project implementing basic RSA encryption and decryption from scratch in C++, with no external crypto libraries.

## Description

The program walks through the full RSA pipeline by hand:

- **Key generation:** takes two primes `p` and `q` and a public exponent `e`, then computes `n = p * q` and `φ(n) = (p-1)(q-1)`. The private exponent `d` is the modular inverse of `e` mod `φ(n)`, found with the extended Euclidean algorithm.
- **Input validation:** rejects `p` or `q` that aren't prime, and any `e` that isn't coprime to `φ(n)`.
- **Text encryption:** cleans the message (keeps letters only, converts to uppercase), pads it with `X` to a multiple of the block size, converts each block of letters into a number (`A=00 ... Z=25`, two digits per letter), and encrypts each block with `M^e mod n`.
- **Output format:** each ciphertext block is written with leading zeros so it is as wide as `n`, with blocks separated by spaces.
- **Decryption:** reverses the process with `C^d mod n` and converts the numbers back to letters. Padding `X`s show up at the end of the decrypted text.

The block size is chosen so that every block value stays below `n`.

## How to run

Run the demo:

```bash
g++ -std=c++17 -O2 rsa.cpp Demo.cpp -o demo
./demo
```

Run the tests:

```bash
g++ -std=c++17 -O2 rsa.cpp test_rsa.cpp -o test_rsa
./test_rsa
```

## Example

```
Enter value for p: 53
Enter value for q: 61
Enter value for e: 17
Public Key: n = 3233, e = 17
Private Key: d = 2753
Block Size: 2 letters
Type Secret Message: Hello
Cleaned: HELLO
Ciphertext: 0328 0474 3206
Decrypted: HELLOX
```

## Note

This is an educational project. Textbook RSA with small primes is not secure and should not be used to protect real data.