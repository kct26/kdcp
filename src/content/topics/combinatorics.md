---
title: Combinatorics
summary: Count with factorials and binomial coefficients, modulo a prime.
---

Counting answers grow fast, so problems ask for them **modulo a prime** $p$, usually $10^9 + 7$. Adding and multiplying modulo $p$ is easy; dividing needs a **modular inverse**. With factorials and their inverses computed once, every binomial coefficient $\binom{n}{k}$ costs $O(1)$.

## How it works

$\binom{n}{k}$ is the number of ways to choose $k$ items out of $n$, and equals $\dfrac{n!}{k!\,(n-k)!}$. To divide by $k!$ modulo a prime $p$, multiply by its inverse instead. By **Fermat's little theorem**, $a^{p-1} \equiv 1 \pmod p$ for $a$ not divisible by $p$, so

$$
a^{-1} \equiv a^{p-2} \pmod{p},
$$

which fast power computes in $O(\log p)$.

```array
n=0: 1 . . . .
n=1: 1 1 . . .
n=2: 1 2 1 . .
n=3: 1 3 3 1 .
n=4: 1 4 6 4 1
hl 4:2
hl2 3:1 3:2
cap Pascal's triangle: row $n$ holds $\binom{n}{0}, \ldots, \binom{n}{n}$, and each value is the sum of the two above it: $\binom{4}{2} = \binom{3}{1} + \binom{3}{2} = 6$.
```

## Steps

### Fast power
Compute $b^e$ by squaring: if the lowest bit of $e$ is set, multiply the result by $b$; then square $b$ and halve $e$. **Complexity:** $O(\log e)$.

```cpp
const long long MOD = 1000000007;
auto power = [&](long long b, long long e) {
    long long r = 1;
    b %= MOD;
    for (; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
};
cout << power(2, 10) << ' ' << power(3, MOD - 2) * 3 % MOD << '\n';   // 1024 1
```

### Factorials and their inverses
Build `f[i]` $= i!$ upwards. Compute the inverse of the largest one with fast power, then go down with `invf[i - 1] = invf[i] * i`, because $\dfrac{1}{(i-1)!} = \dfrac{i}{i!}$. **Complexity:** $O(n + \log p)$.

### Binomial coefficient
$\binom{n}{k}$ = `f[n] * invf[k] * invf[n - k]`, and $0$ when $k < 0$ or $k > n$. **Complexity:** $O(1)$ per query.

```cpp
const long long MOD = 1000000007;
const int N = 20;
auto power = [&](long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
};
vector<long long> f(N + 1), invf(N + 1);
f[0] = 1;
for (int i = 1; i <= N; i++) f[i] = f[i - 1] * i % MOD;
invf[N] = power(f[N], MOD - 2);
for (int i = N; i > 0; i--) invf[i - 1] = invf[i] * i % MOD;
auto C = [&](int n, int k) -> long long {
    if (k < 0 || k > n) return 0;
    return f[n] * invf[k] % MOD * invf[n - k] % MOD;
};
cout << C(5, 2) << ' ' << C(10, 3) << ' ' << C(3, 5) << '\n';   // 10 120 0
```

### Stars and bars
The number of ways to split $n$ identical items among $k$ people (some may get none) is $\binom{n + k - 1}{k - 1}$: write $n$ stars and $k - 1$ bars in a row, and choose where the bars go. For example $2$ apples among $3$ children: $\binom{4}{2} = 6$.

### Catalan numbers
The number of balanced bracket sequences of length $2n$ is $\dfrac{1}{n+1}\dbinom{2n}{n}$: $1, 1, 2, 5, 14, \ldots$ For $n = 3$ these are `((()))`, `(()())`, `(())()`, `()(())`, `()()()`.

### Derangements
A **derangement** is a permutation where no element stays in its place. Their number satisfies $D(n) = (n - 1)\big(D(n-1) + D(n-2)\big)$ with $D(0) = 1$, $D(1) = 0$. **Complexity:** $O(n)$.

```cpp
vector<long long> D(7);
D[0] = 1, D[1] = 0;
for (int n = 2; n <= 6; n++) D[n] = (n - 1) * (D[n - 1] + D[n - 2]);
for (long long x : D) cout << x << ' ';   // 1 0 1 2 9 44 265
```

## Example: Binomial Coefficients
**Problem.** Answer $q \le 10^5$ queries: print $\binom{a}{b}$ modulo $10^9 + 7$, where $0 \le b \le a \le 10^6$.

**Idea.** Computing each one from scratch would be too slow. Precompute factorials and inverse factorials up to $10^6$ once in $O(10^6)$; then each query is three multiplications.

```cpp
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;
const int N = 1000000;
long long f[N + 1], invf[N + 1];

long long power(long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

int main() {
    f[0] = 1;
    for (int i = 1; i <= N; i++) f[i] = f[i - 1] * i % MOD;
    invf[N] = power(f[N], MOD - 2);
    for (int i = N; i > 0; i--) invf[i - 1] = invf[i] * i % MOD;
    int q;
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << f[a] * invf[b] % MOD * invf[a - b] % MOD << '\n';
    }
}
```

## Example: Christmas Party
**Problem.** $n$ children each bring a gift. Count the ways to hand the gifts out so that nobody gets their own gift, modulo $10^9 + 7$.

**Idea.** This is the number of derangements $D(n)$. Why the recurrence: child $1$ gets the gift of some child $j$ ($n - 1$ choices). If $j$ gets gift $1$, the other $n - 2$ children form a smaller derangement: $D(n-2)$. If not, treat "gift $1$" as $j$'s forbidden gift, which leaves a derangement of $n - 1$ children: $D(n-1)$.

```array
n: 1 2 3 4 5
D: 0 1 2 9 44
hl 1:3
cap $D(4) = 3 \cdot (D(3) + D(2)) = 3 \cdot (2 + 1) = 9$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    int n;
    cin >> n;
    vector<long long> D(max(n + 1, 2));
    D[0] = 1, D[1] = 0;
    for (int i = 2; i <= n; i++) D[i] = (i - 1) * (D[i - 1] + D[i - 2]) % MOD;
    cout << D[n] << '\n';
}
```

## Common mistakes
- Dividing with `/` under a modulo; multiply by the modular inverse instead.
- Overflow in `a * b % MOD * c`: each product must be taken modulo before the next multiplication, and all values must be `long long`.
- Fermat's inverse only works when $p$ is prime and $a$ is not a multiple of $p$.
- Precomputing factorials only up to $n$ when the formula needs $n + k - 1$ or $2n$.

## Problems
- [Exponentiation](https://cses.fi/problemset/task/1095) Easy
- [Binomial Coefficients](https://cses.fi/problemset/task/1079) Easy
- [Creating Strings II](https://cses.fi/problemset/task/1715) Easy
- [Distributing Apples](https://cses.fi/problemset/task/1716) Easy
- [Christmas Party](https://cses.fi/problemset/task/1717) Medium
- [Bracket Sequences I](https://cses.fi/problemset/task/2064) Medium
- [Beautiful Numbers](https://codeforces.com/problemset/problem/300/C) Medium
- [Count the Arrays](https://codeforces.com/problemset/problem/1312/D) Medium
