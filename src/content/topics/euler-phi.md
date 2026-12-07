---
title: Euler's Totient
summary: φ(n) counts the numbers up to n that are coprime to n; key to modular powers.
---

$$
\varphi(n) = n \prod_{p \mid n} \left(1 - \frac{1}{p}\right)
$$

where the product is over the distinct primes $p$ that divide $n$.

Facts:

- **Euler's theorem**: $a^{\varphi(m)} \equiv 1 \pmod{m}$ when $\gcd(a, m) = 1$. Fermat's little theorem is the case where $m$ is prime.
- **Exponent reduction**: for a prime $p$ and $a$ not divisible by $p$,

$$
a^{b^c} \bmod p = a^{\,b^c \bmod (p-1)} \bmod p
$$

- $\displaystyle\sum_{d \mid n} \varphi(d) = n$, and so $\displaystyle\sum_{i=1}^{n} \gcd(i, n) = \sum_{d \mid n} d \cdot \varphi\left(\frac{n}{d}\right)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

long long phi(long long n) {
    long long r = n;
    for (long long p = 2; p * p <= n; p++) if (n % p == 0) {
        while (n % p == 0) n /= p;
        r -= r / p;
    }
    if (n > 1) r -= r / n;
    return r;
}

vector<int> phiSieve(int N) {
    vector<int> ph(N + 1);
    iota(ph.begin(), ph.end(), 0);
    for (int i = 2; i <= N; i++) if (ph[i] == i)          // i is prime
        for (int j = i; j <= N; j += i) ph[j] -= ph[j] / i;
    return ph;
}
```

## Problems
- [Exponentiation II](https://cses.fi/problemset/task/1712) Easy
- [Divisor Analysis](https://cses.fi/problemset/task/2182) Medium
- [Sum of Divisors](https://cses.fi/problemset/task/1082) Medium
