---
title: Sieve of Eratosthenes
summary: Find every prime up to n at once, and factorize numbers fast with smallest prime factors.
---

Testing one number for being prime takes $O(\sqrt{n})$. When you need **all** primes up to $n$, or need to factorize many numbers, the **sieve of Eratosthenes** finds them together in $O(n \log \log n)$, which is almost $O(n)$.

## How it works

Write the numbers $2, 3, \ldots, n$. The smallest number not crossed out is prime; cross out all its multiples. Repeat with the next number that is not crossed out. Every composite number gets crossed out by one of its prime factors, so the numbers left are exactly the primes.

```array
2..: 2 3 4 5 6 7 8 9 10 11 12 13
hl 0 1 3 5 9 11
dim 2 4 6 7 8 10
cap Up to $13$: crossing out multiples of $2$ and $3$ leaves the primes $2, 3, 5, 7, 11, 13$ (green).
```

Two details make it fast. For a prime $p$, start crossing out at $p^2$: smaller multiples $k \cdot p$ with $k < p$ were already crossed out by a smaller prime. And you can stop at $p \le \sqrt{n}$: a composite number $\le n$ has a prime factor $\le \sqrt{n}$.

## Steps

### Mark the primes
`isPrime[i]` starts as `true` for every $i \ge 2$. For each `i` with `i * i <= n` that is still prime, set `isPrime[j] = false` for `j = i * i, i * i + i, ...`. **Complexity:** $O(n \log \log n)$.

```cpp
int n = 30;
vector<bool> isPrime(n + 1, true);
isPrime[0] = isPrime[1] = false;
for (int i = 2; 1LL * i * i <= n; i++)
    if (isPrime[i])
        for (int j = i * i; j <= n; j += i) isPrime[j] = false;
for (int i = 2; i <= n; i++)
    if (isPrime[i]) cout << i << ' ';   // 2 3 5 7 11 13 17 19 23 29
```

### Smallest prime factor
Store `spf[x]`, the smallest prime that divides `x`, instead of true/false. To factorize `x`, divide by `spf[x]` again and again. **Complexity:** $O(n \log \log n)$ to build, then $O(\log x)$ per factorization, because each division at least halves `x`.

```cpp
int n = 100;
vector<int> spf(n + 1, 0);
for (int i = 2; i <= n; i++)
    if (spf[i] == 0)                       // i is prime
        for (int j = i; j <= n; j += i)
            if (spf[j] == 0) spf[j] = i;
int x = 84;
while (x > 1) {
    cout << spf[x] << ' ';                 // 2 2 3 7
    x /= spf[x];
}
```

### Divisor counts for every number
For each `d`, add $1$ to every multiple of `d`. Each `d` touches $\dfrac{n}{d}$ numbers, and $\dfrac{n}{1} + \dfrac{n}{2} + \ldots + \dfrac{n}{n} \approx n \ln n$. **Complexity:** $O(n \log n)$.

```cpp
int n = 12;
vector<int> divs(n + 1, 0);
for (int d = 1; d <= n; d++)
    for (int m = d; m <= n; m += d) divs[m]++;
cout << divs[12] << '\n';   // 6: 1 2 3 4 6 12
```

## Example: Counting Divisors
**Problem.** For each of $n \le 10^5$ numbers $x \le 10^6$, print how many divisors it has.

**Idea.** If $x = p_1^{e_1} \cdot p_2^{e_2} \cdots$, a divisor picks each exponent from $0$ to $e_i$, so there are $(e_1 + 1)(e_2 + 1) \cdots$ divisors. Build the smallest prime factor table up to $10^6$ once, then factorize each $x$ in $O(\log x)$. For example $84 = 2^2 \cdot 3 \cdot 7$ has $3 \cdot 2 \cdot 2 = 12$ divisors.

```tree
(84 (2) (42 (2) (21 (3) (7))))
hl 2 3 7
cap Dividing by the smallest prime factor each time: $84 = 2 \cdot 2 \cdot 3 \cdot 7$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1000000;
int spf[MAXV + 1];

int main() {
    for (int i = 2; i <= MAXV; i++)
        if (spf[i] == 0)
            for (int j = i; j <= MAXV; j += i)
                if (spf[j] == 0) spf[j] = i;
    int n;
    cin >> n;
    while (n--) {
        int x;
        cin >> x;
        int answer = 1;
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) x /= p, e++;
            answer *= e + 1;
        }
        cout << answer << '\n';
    }
}
```

## Example: T-primes
**Problem.** A **T-prime** has exactly three divisors. For each of $n$ numbers $x \le 10^{12}$, say whether it is a T-prime.

**Idea.** Divisors come in pairs $d$ and $\dfrac{x}{d}$, so an odd count means $x$ is a perfect square $s^2$, with divisors $1, s, s^2$ and nothing else exactly when $s$ is prime. So $x$ is a T-prime when $x = s^2$ and $s$ is prime. Since $s \le 10^6$, sieve up to $10^6$ once. Compute $s$ with `sqrtl` and adjust it by one, because floating point can be off.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int LIM = 1000000;
    vector<bool> isPrime(LIM + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; 1LL * i * i <= LIM; i++)
        if (isPrime[i])
            for (int j = i * i; j <= LIM; j += i) isPrime[j] = false;
    int n;
    cin >> n;
    while (n--) {
        long long x;
        cin >> x;
        long long s = sqrtl((long double)x);
        while (s * s > x) s--;
        while ((s + 1) * (s + 1) <= x) s++;
        cout << (s * s == x && isPrime[s] ? "YES" : "NO") << '\n';
    }
}
```

## Common mistakes
- Writing `i * i <= n` with `int` when `n` is near $2^{31}$: it overflows. Use `1LL * i * i`.
- Forgetting that $0$ and $1$ are not prime.
- Making the sieve bigger than needed: $10^8$ booleans is about 100 MB as `vector<int>`, so use `vector<bool>` or `bitset`.
- Factorizing with `spf` without building it up to the largest value.

## Problems
- [Almost Prime](https://codeforces.com/problemset/problem/26/A) Easy
- [T-primes](https://codeforces.com/problemset/problem/230/B) Easy
- [Counting Divisors](https://cses.fi/problemset/task/1713) Easy
- [Common Divisors](https://cses.fi/problemset/task/1081) Medium
- [Colliders](https://codeforces.com/problemset/problem/154/B) Medium
- [Prime Sieve](https://open.kattis.com/problems/primesieve) Easy
