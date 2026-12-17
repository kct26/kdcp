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

### Divisor lists for every number
The same loop can store the divisors themselves: for each `d`, push `d` into the list of every multiple of `d`. Each list comes out in increasing order. **Complexity:** $O(n \log n)$ time and memory, about $1.4 \cdot 10^7$ numbers for $n = 10^6$, so keep $n$ near $10^5$ to $10^6$.

```cpp
int n = 12;
vector<vector<int>> divisors(n + 1);
for (int d = 1; d <= n; d++)
    for (int m = d; m <= n; m += d) divisors[m].push_back(d);
for (int d : divisors[12]) cout << d << ' ';   // 1 2 3 4 6 12
```

## Example: FPRIME
**Problem.** There are $K \le 10^6$ numbers $N \le 10^7$. For each one print `YES` if it is prime and `NO` otherwise.

**Idea.** Testing each number up to $\sqrt{N} \approx 3200$ costs about $10^6 \cdot 3200 \approx 3 \cdot 10^9$ steps, which is too slow. Sieve once up to $10^7$ instead, then every question is one lookup `isPrime[N]`. Starting the inner loop at `2 * i` instead of `i * i` gives the same table, only a little slower; the work is at most $\dfrac{L}{2} + \dfrac{L}{3} + \ldots \le L \ln L$ for $L = 10^7$.

```cpp
#include <bits/stdc++.h>
using namespace std;

const int LIM = 10000000;
vector<bool> isPrime(LIM + 1, true);

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; 1LL * i * i <= LIM; i++)
        if (isPrime[i])
            for (int j = i * i; j <= LIM; j += i) isPrime[j] = false;
    int k;
    cin >> k;
    while (k--) {
        int x;
        cin >> x;
        cout << (isPrime[x] ? "YES" : "NO") << '\n';
    }
}
```

## Example: Counting Divisors
**Problem.** For each of $n \le 10^5$ numbers $x \le 10^6$, print how many divisors it has.

**Idea.** Fill a table `cnt[x]` for every $x \le 10^6$ at once: each $d$ is a divisor of $d, 2d, 3d, \ldots$, so add $1$ to each of them. That is $\dfrac{L}{1} + \dfrac{L}{2} + \ldots \approx L \ln L \approx 1.4 \cdot 10^7$ steps for $L = 10^6$, then each question is `cnt[x]`. Pushing `d` into a list instead of counting gives the divisors themselves. Another way is to factorize $x = p_1^{e_1} p_2^{e_2} \cdots$ with smallest prime factors and multiply $(e_1 + 1)(e_2 + 1) \cdots$; for $84 = 2^2 \cdot 3 \cdot 7$ that is $3 \cdot 2 \cdot 2 = 12$.

```tree
(84 (2) (42 (2) (21 (3) (7))))
hl 2 3 7
cap Dividing by the smallest prime factor each time: $84 = 2 \cdot 2 \cdot 3 \cdot 7$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

const int LIM = 1000000;
int cnt[LIM + 1];

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    for (int d = 1; d <= LIM; d++)
        for (int m = d; m <= LIM; m += d) cnt[m]++;
    int n;
    cin >> n;
    while (n--) {
        int x;
        cin >> x;
        cout << cnt[x] << '\n';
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
- [FPRIME](https://oj.vnoi.info/problem/fc075_fprime) Easy
- [Video Cards](https://codeforces.com/problemset/problem/731/F) Hard
- [Farmer John's Last Wish](https://codeforces.com/problemset/problem/2148/G) Hard
