---
title: Inclusion–Exclusion & Möbius
summary: Count by adding and subtracting over intersections; Möbius inversion for gcd problems.
---

To count the elements that have **at least one** of several properties, adding up the counts of each property counts some elements more than once. **Inclusion–exclusion** fixes this by adding the single properties, subtracting the pairs, adding the triples, and so on. For questions about divisibility and gcd, the **Möbius function** $\mu$ packs these signs into one number per divisor.

## How it works

For two sets, $|A \cup B| = |A| + |B| - |A \cap B|$. In general, take every non-empty group $S$ of properties, count the elements that have **all** of them, and add the count when $|S|$ is odd, subtract it when $|S|$ is even.

```array
x: 1 2 3 4 5 6 7 8 9 10 11 12
by2: . ✓ . ✓ . ✓ . ✓ . ✓ . ✓
by3: . . ✓ . . ✓ . . ✓ . . ✓
hl 1:5 1:11 2:5 2:11
cap From $1$ to $12$: $6$ multiples of $2$ and $4$ multiples of $3$, but $6$ and $12$ (green) are counted twice. So $6 + 4 - 2 = 8$ numbers are divisible by $2$ or $3$.
```

## Steps

### Loop over subsets of properties
With $k$ properties, loop over the masks $1$ to $2^k - 1$, count the elements with all chosen properties, and add or subtract by the parity of the popcount. **Complexity:** $O(2^k)$ times the cost of one count.

```cpp
long long n = 20;
vector<long long> p = {2, 3};
long long total = 0;
for (int mask = 1; mask < (1 << p.size()); mask++) {
    long long prod = 1;
    for (int i = 0; i < (int)p.size(); i++)
        if (mask >> i & 1) prod *= p[i];
    total += (__builtin_popcount(mask) % 2 ? 1 : -1) * (n / prod);
}
cout << total << '\n';   // 13: 10 + 6 - 3
```

### The Möbius function
$\mu(1) = 1$; $\mu(n) = 0$ if a square of a prime divides $n$; otherwise $\mu(n) = (-1)^k$ for $n$ with $k$ prime factors. A linear sieve computes it for all $n \le N$. **Complexity:** $O(N)$.

```cpp
int N = 10;
vector<int> mu(N + 1, 0), primes;
vector<char> composite(N + 1, 0);
mu[1] = 1;
for (int i = 2; i <= N; i++) {
    if (!composite[i]) primes.push_back(i), mu[i] = -1;
    for (int p : primes) {
        if ((long long)i * p > N) break;
        composite[i * p] = 1;
        if (i % p == 0) { mu[i * p] = 0; break; }   // p squared divides i*p
        mu[i * p] = -mu[i];
    }
}
for (int i = 1; i <= N; i++) cout << mu[i] << ' ';   // 1 -1 -1 0 -1 1 -1 0 0 1
```

### Counting coprime things
The key fact: $\sum_{d \mid g} \mu(d)$ is $1$ when $g = 1$ and $0$ otherwise. So the number of pairs with gcd $1$ is $\sum_d \mu(d) \cdot (\text{pairs where } d \text{ divides both})$, which is inclusion–exclusion over the primes. **Complexity:** $O(N \log N)$ to count multiples of every $d \le N$.

## Example: Prime Multiples
**Problem.** Given $n \le 10^{18}$ and $k \le 20$ distinct primes, count the numbers from $1$ to $n$ divisible by at least one of the primes.

**Idea.** Inclusion–exclusion over the $2^k$ subsets of primes: the numbers divisible by all primes of a subset are the multiples of their product, $\lfloor n / \mathit{prod} \rfloor$ of them. Stop a product as soon as it would exceed $n$ (it then contributes $0$), which also prevents overflow. $O(2^k \cdot k)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    int k;
    cin >> n >> k;
    vector<long long> p(k);
    for (auto& x : p) cin >> x;
    long long answer = 0;
    for (int mask = 1; mask < (1 << k); mask++) {
        long long prod = 1;
        bool tooBig = false;
        for (int i = 0; i < k && !tooBig; i++)
            if (mask >> i & 1) {
                if (prod > n / p[i]) tooBig = true;
                else prod *= p[i];
            }
        if (tooBig) continue;
        answer += (__builtin_popcount(mask) % 2 ? 1 : -1) * (n / prod);
    }
    cout << answer << '\n';
}
```

## Example: Counting Coprime Pairs
**Problem.** Given $n \le 10^5$ numbers up to $10^6$, count the pairs with gcd $1$.

**Idea.** For every $d$, let $c_d$ be how many numbers are multiples of $d$; then $\binom{c_d}{2}$ pairs have $d$ as a common divisor. The answer is $\sum_d \mu(d) \binom{c_d}{2}$. Computing every $c_d$ by walking over the multiples of $d$ costs $O(M \log M)$ for $M = 10^6$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const int M = 1000000;
    int n;
    scanf("%d", &n);
    vector<int> have(M + 1, 0);
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        have[x]++;
    }
    vector<int> mu(M + 1, 0), primes;
    vector<char> composite(M + 1, 0);
    mu[1] = 1;
    for (int i = 2; i <= M; i++) {
        if (!composite[i]) primes.push_back(i), mu[i] = -1;
        for (int p : primes) {
            if ((long long)i * p > M) break;
            composite[i * p] = 1;
            if (i % p == 0) { mu[i * p] = 0; break; }
            mu[i * p] = -mu[i];
        }
    }
    long long answer = 0;
    for (int d = 1; d <= M; d++) {
        if (mu[d] == 0) continue;
        long long c = 0;
        for (int m = d; m <= M; m += d) c += have[m];
        answer += mu[d] * c * (c - 1) / 2;
    }
    printf("%lld\n", answer);
}
```

## Common mistakes
- Getting the signs backwards: odd-sized groups are added, even-sized groups subtracted.
- Overflow when multiplying many primes: check `prod > n / p` before multiplying.
- Using inclusion–exclusion over $k = 40$ properties: $2^{40}$ subsets is too many.
- Forgetting $\mu(d) = 0$ for numbers with a squared prime factor.

## Problems
- [Prime Multiples](https://cses.fi/problemset/task/2185) Easy
- [Christmas Party](https://cses.fi/problemset/task/1717) Medium
- [Counting Coprime Pairs](https://cses.fi/problemset/task/2417) Medium
- [Coprime Subsequences](https://codeforces.com/problemset/problem/803/F) Hard
