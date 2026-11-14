# RSA-Encryption

A discrete mathematics project implementing basic RSA encryption and decryption from scratch in C++, with no external crypto libraries.

## Description

The program walks through the full RSA pipeline by hand:

- **Key generation:** takes two primes `p` and `q` and a public exponent `e`, then computes `n = p * q` and `φ(n) = (p-1)(q-1)`. The private exponent `d` is the modular inverse of `e` mod `φ(n)`, found with the extended Euclidean algorithm.
- **Input validation:** rejects `p` or `q` that aren't prime, and any `e` that isn't coprime to `φ(n)`.
- **Text encryption:** cleans the message (keeps letters only, converts to uppercase), pads it with `X` to a multiple of the block size, converts each block of letters into a number (`A=00 ... Z=25`, two digits per letter), and encrypts each block with `M^e mod n`.
- **Output format:** each ciphertext block is written with leading zeros so it is as wide as `n`, with blocks separated by spaces.
- **Decryption:** reverses the process with `C^d mod n` and converts the numbers back to letters. Padding `X`s show up at the end of the decrypted text.
- **Key breaking:** a demo that recovers the private key from a public key by factoring `n`, showing why RSA depends on `n` being hard to factor.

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

Run the key-breaking demo:

```bash
g++ -std=c++17 -O2 rsa.cpp break_key.cpp -o break_key
./break_key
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

## Breaking a key

`break_key.cpp` takes only public information (`n`, `e`, and a ciphertext), finds a factor of `n` by trial division, rebuilds `φ(n)` and the private key, and decrypts the message. The values are hardcoded in `main`.

```
p: 1000003
q: 1000033
Private Key: 983264276609
Decrypted Message: NUMBERTHEORYISFUNX
```

Here `n = 1000036000099` is about 10¹², so the search takes roughly a million steps and finishes instantly. This works only because `n` is tiny. Trial division needs about √n steps, so every extra digit in `n` makes it much slower, and it is hopeless at real key sizes (2048-bit and up).

## Limits

- **Modulus:** `n = p * q` must be below 2⁶³ ≈ 9.2 × 10¹⁸. Modular multiplication is done by double-and-add (`mul_mod`), which never forms a product larger than `2n`, so it stays inside `unsigned long long` as long as `n < 2⁶³`. There is no 128-bit arithmetic, so the code builds with any C++17 compiler.
- **Minimum modulus:** `n` must be greater than 25, otherwise not even one letter fits in a block.
- **Block size:** between 1 and 9 letters per block, chosen as the largest `k` for which any block of `k` letters (at most `2525...25`) is below `n`. 9 is the cap, and `n < 2⁶³` means 10 letters would never fit anyway.
- **Ciphertext width:** each block is zero-padded to the number of digits in `n`, at most 19 digits.
- **Primality check:** `p` and `q` are tested by trial division up to √p, so very large primes (around 10¹⁸) take billions of steps. Primes up to about 10⁹ are instant.
- **Key breaking:** `break_key` uses trial division on `n`, so it is practical only up to roughly `n ≈ 10¹⁴` to `10¹⁶`. This is my estimate, not a measurement.
- **Messages:** only the letters A to Z are supported. Digits, spaces and punctuation are removed before encryption, and case is not preserved.

## Note

This is an educational project. Textbook RSA with small primes is not secure and should not be used to protect real data.