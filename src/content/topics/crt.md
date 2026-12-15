---
title: Chinese Remainder Theorem
summary: Combine several conditions x ≡ a (mod m) into one.
---

The **Chinese Remainder Theorem** (CRT) says that if $m_1, \ldots, m_k$ are pairwise coprime, then the conditions $x \equiv a_i \pmod{m_i}$ have exactly one solution modulo $M = m_1 m_2 \cdots m_k$. Combining two conditions at a time with the extended Euclidean algorithm finds it, and the same method also handles moduli that are **not** coprime (where there may be no solution).

## How it works

```array
x: 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14
mod3: 0 1 2 0 1 2 0 1 2 0 1 2 0 1 2
mod5: 0 1 2 3 4 0 1 2 3 4 0 1 2 3 4
hl 0:8 1:8 2:8
cap $x \equiv 2 \pmod 3$ and $x \equiv 3 \pmod 5$: among $0, \ldots, 14$ only $x = 8$ fits, and the pattern repeats every $15$.
```

To combine $x \equiv a \pmod n$ and $x \equiv b \pmod m$, write $x = a + n t$. The second condition becomes $n t \equiv b - a \pmod m$. With $g = \gcd(n, m)$ this is solvable only if $g$ divides $b - a$, and then

$$
t \equiv \frac{b - a}{g} \cdot p \pmod{\frac{m}{g}}, \qquad \text{where } n p + m q = g.
$$

The combined condition is $x \equiv a + n t$ modulo $\mathrm{lcm}(n, m) = \frac{n}{g} \cdot m$.

## Steps

### Combine two conditions
Run `extgcd(n, m)`, check that $g$ divides $b - a$, compute $t$ and the new modulus. Products reach $10^{18} \cdot 10^9$ when moduli are large, so use `__int128`. **Complexity:** $O(\log \min(n, m))$.

### Combine many conditions
Fold them one at a time: combine the first two, then combine the result with the third, and so on. If any step fails, there is no solution. **Complexity:** $O(k \log M)$.

```cpp
function<long long(long long, long long, long long&, long long&)> extgcd =
    [&](long long a, long long b, long long& x, long long& y) -> long long {
    if (b == 0) { x = 1, y = 0; return a; }
    long long x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1, y = x1 - (a / b) * y1;
    return g;
};
long long a = 0, n = 1;   // x = 0 (mod 1): no condition yet
for (auto [b, m] : vector<pair<long long, long long>>{{2, 3}, {3, 5}, {2, 7}}) {
    long long p, q, g = extgcd(n, m, p, q);   // assumes a solution exists
    long long t = (long long)((__int128)((b - a) / g) * p % (m / g));
    a = a + n * t, n = n / g * m;
    a = (a % n + n) % n;
}
cout << a << ' ' << n << '\n';   // 23 105
```

## Example: Chinese Remainder
**Problem.** For each test, find $x$ with $x \equiv a \pmod n$ and $x \equiv b \pmod m$, where $n$ and $m$ are coprime and at most $10^9$. Print $x$ and $K = nm$ with $0 \le x < K$.

**Idea.** With coprime moduli $g = 1$, so $t = (b - a) \cdot n^{-1} \bmod m$, using the inverse of $n$ modulo $m$ from `extgcd`. Then $x = a + n t$.

```cpp
#include <bits/stdc++.h>
using namespace std;

long long extgcd(long long a, long long b, long long& x, long long& y) {
    if (b == 0) { x = 1, y = 0; return a; }
    long long x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1, y = x1 - (a / b) * y1;
    return g;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        long long a, n, b, m, inv, k;
        cin >> a >> n >> b >> m;
        extgcd(n % m, m, inv, k);   // inverse of n modulo m
        inv = (inv % m + m) % m;
        long long t = (long long)(((__int128)(b - a) % m + m) % m * inv % m);
        cout << a + n * t << ' ' << n * m << '\n';
    }
}
```

## Example: Chinese Remainder (non-coprime)
**Problem.** The same, but $n$ and $m$ need not be coprime. Print $x$ and $K = \mathrm{lcm}(n, m)$, or `no solution`.

**Idea.** The general formula from above: check that $g$ divides $b - a$, take $t$ modulo $m / g$, and the answer modulo $\frac{n}{g} m$.

```cpp
#include <bits/stdc++.h>
using namespace std;

long long extgcd(long long a, long long b, long long& x, long long& y) {
    if (b == 0) { x = 1, y = 0; return a; }
    long long x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1, y = x1 - (a / b) * y1;
    return g;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        long long a, n, b, m, p, q;
        cin >> a >> n >> b >> m;
        long long g = extgcd(n, m, p, q);
        if ((b - a) % g != 0) {
            cout << "no solution\n";
            continue;
        }
        long long mg = m / g;
        __int128 t = (__int128)((b - a) / g % mg) * (p % mg) % mg;
        if (t < 0) t += mg;
        long long K = n / g * m;
        cout << (long long)((a + n * t) % K) << ' ' << K << '\n';
    }
}
```

## Common mistakes
- Assuming a solution always exists when the moduli are not coprime.
- Overflow in $n \cdot t$ or in $(b - a) \cdot p$: use `__int128`.
- Taking $t$ modulo $m$ instead of $m / g$, so the answer is not the smallest one.
- Forgetting to make the result non-negative.

## Problems
- [Chinese Remainder](https://open.kattis.com/problems/chineseremainder) Easy
- [Chinese Remainder (non-coprime)](https://open.kattis.com/problems/generalchineseremainder) Medium
