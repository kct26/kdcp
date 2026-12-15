---
title: Euler's Totient
summary: φ(n) counts the numbers up to n that are coprime to n; it is the key to huge modular powers.
---

**Euler's totient** $\varphi(n)$ is the number of integers from $1$ to $n$ that have no common factor with $n$. It matters because of **Euler's theorem**: if $\gcd(a, m) = 1$ then $a^{\varphi(m)} \equiv 1 \pmod{m}$. So exponents can be reduced modulo $\varphi(m)$, which makes powers like $a^{b^c}$ computable. For a prime $p$, $\varphi(p) = p - 1$ and the theorem is **Fermat's little theorem**.

## How it works

Counting from the prime factors: each prime $p$ dividing $n$ removes a $\frac{1}{p}$ share of the numbers, so

$$
\varphi(n) = n \prod_{p \mid n} \left(1 - \frac{1}{p}\right).
$$

```array
x: 1 2 3 4 5 6 7 8 9 10 11 12
hl 0:0 0:4 0:6 0:10
cap Numbers coprime to $12$ (green): $1, 5, 7, 11$. Indeed $\varphi(12) = 12 \cdot \frac{1}{2} \cdot \frac{2}{3} = 4$.
```

## Operations

### `phi(n)`
Trial division up to $\sqrt{n}$: for each prime factor $p$, do `result -= result / p` and divide $p$ out of $n$. If a factor bigger than $\sqrt{n}$ is left, handle it the same way. **Complexity:** $O(\sqrt{n})$.

```cpp
auto phi = [](long long n) {
    long long result = n;
    for (long long p = 2; p * p <= n; p++)
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            result -= result / p;
        }
    if (n > 1) result -= result / n;   // one prime factor above sqrt(n)
    return result;
};
cout << phi(36) << ' ' << phi(7) << ' ' << phi(1) << '\n';   // 12 6 1
```

### `phi[1..N]` by sieve
Start with `phi[i] = i`; for every prime $p$ (still `phi[p] == p`), apply `phi[m] -= phi[m] / p` to all its multiples. **Complexity:** $O(N \log \log N)$.

```cpp
int N = 10;
vector<int> phi(N + 1);
iota(phi.begin(), phi.end(), 0);
for (int p = 2; p <= N; p++)
    if (phi[p] == p)   // p is prime
        for (int m = p; m <= N; m += p) phi[m] -= phi[m] / p;
for (int i = 1; i <= N; i++) cout << phi[i] << ' ';   // 1 1 2 2 4 2 6 4 6 4
```

### `a^(e mod phi(m))`
If $\gcd(a, m) = 1$, then $a^e \equiv a^{e \bmod \varphi(m)} \pmod m$. For a prime modulus $p$ this means taking the exponent modulo $p - 1$. **Complexity:** $O(1)$ after $\varphi(m)$ is known.

## Example: Exponentiation II
**Problem.** Compute $a^{b^c} \bmod (10^9 + 7)$ for $n$ queries, with $a, b, c \le 10^9$.

**Idea.** $p = 10^9 + 7$ is prime, so the exponent $b^c$ can be taken modulo $p - 1$: first $e = b^c \bmod (p - 1)$, then $a^e \bmod p$, both by fast power. (Here $a < p$, so $a$ is either coprime to $p$ or $0$.)

```cpp
#include <bits/stdc++.h>
using namespace std;

long long power(long long a, long long e, long long m) {
    long long r = 1 % m;
    a %= m;
    for (; e > 0; e >>= 1, a = a * a % m)
        if (e & 1) r = r * a % m;
    return r;
}

int main() {
    const long long P = 1000000007;
    int n;
    scanf("%d", &n);
    while (n--) {
        long long a, b, c;
        scanf("%lld %lld %lld", &a, &b, &c);
        printf("%lld\n", power(a, power(b, c, P - 1), P));
    }
}
```

## Example: Divisor Analysis
**Problem.** A number is given as its prime factorization $\prod x_i^{k_i}$ (up to $10^5$ primes). Print the number of its divisors, their sum and their product, all modulo $10^9 + 7$.

**Idea.** Count: $\prod (k_i + 1)$. Sum: $\prod (1 + x_i + \cdots + x_i^{k_i})$, a geometric series $\frac{x_i^{k_i + 1} - 1}{x_i - 1}$. Product: add the primes one at a time. If the divisors so far have product $P$ and count $D$, adding $x^k$ gives every old divisor times $x^0, \ldots, x^k$:

$$
P' = P^{k+1} \cdot \left(x^{k(k+1)/2}\right)^D.
$$

$D$ appears in an exponent, so keep it modulo $p - 1$ for this formula (Fermat), and a separate copy modulo $p$ for printing.

```cpp
#include <bits/stdc++.h>
using namespace std;

const long long P = 1000000007;

long long power(long long a, long long e, long long m) {
    long long r = 1;
    a %= m;
    for (; e > 0; e >>= 1, a = a * a % m)
        if (e & 1) r = r * a % m;
    return r;
}

int main() {
    int n;
    scanf("%d", &n);
    long long count = 1, countExp = 1, sum = 1, product = 1;   // countExp: count mod P-1
    for (int i = 0; i < n; i++) {
        long long x, k;
        scanf("%lld %lld", &x, &k);
        long long series = (power(x, k + 1, P) - 1 + P) % P * power(x - 1, P - 2, P) % P;
        sum = sum * series % P;
        product = power(product, k + 1, P) * power(power(x, k * (k + 1) / 2, P), countExp, P) % P;
        count = count * (k + 1) % P;
        countExp = countExp * (k + 1) % (P - 1);
    }
    printf("%lld %lld %lld\n", count, sum, product);
}
```

## Common mistakes
- Reducing an exponent modulo $p$ instead of $p - 1$.
- Using $a^{e \bmod \varphi(m)}$ when $\gcd(a, m) \ne 1$: Euler's theorem needs coprime numbers.
- Forgetting the last prime factor bigger than $\sqrt{n}$ in `phi(n)`.
- Writing `result = result * (1 - 1 / p)` in integers, which is $0$; use `result -= result / p`.

## Problems
- [Exponentiation II](https://cses.fi/problemset/task/1712) Easy
- [Divisor Analysis](https://cses.fi/problemset/task/2182) Medium
- [Sum of Divisors](https://cses.fi/problemset/task/1082) Medium
