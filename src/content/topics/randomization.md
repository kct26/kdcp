---
title: Randomized Techniques
summary: Random sampling, shuffling and random hashing that defeat worst-case inputs.
---

A **randomized** algorithm makes random choices. It is not wrong "sometimes" in practice: its chance of failure can be made smaller than $10^{-9}$, while the code stays short and fast. Randomness also protects you from tests made to break one fixed choice, like a known hash function or a fixed pivot.

## How it works

If a random try succeeds with probability at least $p$, then $k$ independent tries all fail with probability at most $(1 - p)^k$. With $p = \dfrac{1}{2}$ and $k = 30$ tries this is below $10^{-9}$.

```array
k: 1 5 10 20 30
fail: 0.5 0.03 0.001 1e-6 1e-9
hl 1:4
cap Chance that all $k$ tries fail when each succeeds with probability $\frac{1}{2}$.
```

## Steps

### A good random generator
Use `mt19937` (or `mt19937_64`) seeded with the clock, not `rand()`, which is slow and only $15$ bits on some compilers. **Complexity:** $O(1)$ per number.

```cpp
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
auto randInt = [&](long long lo, long long hi) { return uniform_int_distribution<long long>(lo, hi)(rng); };
long long x = randInt(1, 6);
cout << (1 <= x && x <= 6) << '\n';   // 1
```

### Random sampling
If the answer is shared by at least half of the elements (or some fixed fraction), pick a random element and test it; repeat a few dozen times. **Complexity:** tries times the cost of one test.

### Shuffle the input
Algorithms that are slow only for a few bad orders become fast on average after `shuffle(a.begin(), a.end(), rng)`. **Complexity:** $O(n)$.

### Random hashing
Give every value a random 64-bit number. A set of values then hashes to the XOR (or sum) of their numbers, which is equal for equal sets and different for different sets with tiny failure chance. For `unordered_map`, a random hash function stops tests built to cause collisions. **Complexity:** $O(1)$ per value.

```cpp
mt19937_64 rng(12345);
map<int, unsigned long long> code;
auto h = [&](vector<int> v) {   // hash of the set of values
    unsigned long long r = 0;
    set<int> s(v.begin(), v.end());
    for (int x : s) {
        if (!code.count(x)) code[x] = rng();
        r ^= code[x];
    }
    return r;
};
cout << (h({3, 1, 2}) == h({2, 3, 1, 1})) << (h({1, 2}) == h({1, 3})) << '\n';   // 10
```

## Example: Sum of Two Values
**Problem.** Find two positions whose values sum to $x$ in an array of $n \le 2 \cdot 10^5$ numbers, or print IMPOSSIBLE.

**Idea.** Go through the array and look up $x - a_i$ among the earlier values in a hash map. A plain `unordered_map<int, int>` can be attacked with values that all fall into the same bucket, making it $O(n^2)$. A hash that mixes the key with a random number fixed at the start of the program (splitmix64) prevents this.

```cpp
#include <bits/stdc++.h>
using namespace std;

struct SafeHash {
    static unsigned long long mix(unsigned long long z) {   // splitmix64
        z += 0x9e3779b97f4a7c15ULL;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        return z ^ (z >> 31);
    }
    size_t operator()(unsigned long long x) const {
        static const unsigned long long seed = chrono::steady_clock::now().time_since_epoch().count();
        return mix(x + seed);
    }
};

int main() {
    int n;
    long long x;
    cin >> n >> x;
    unordered_map<long long, int, SafeHash> seen;   // value -> position
    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;
        auto it = seen.find(x - a);
        if (it != seen.end()) {
            cout << it->second << ' ' << i << '\n';
            return 0;
        }
        seen[a] = i;
    }
    cout << "IMPOSSIBLE\n";
}
```

## Example: Kuroni and the Punishment
**Problem.** An array of $n \le 2 \cdot 10^5$ numbers up to $10^{12}$. One operation adds or subtracts $1$ from an element (elements must stay positive). Find the fewest operations that make the gcd of the whole array greater than $1$.

**Idea.** Making every element even costs at most $n$, so in an optimal answer at least half of the elements change by at most $1$ (otherwise the cost would exceed $n$). So pick a random element $a$: with probability at least $\frac{1}{2}$, the final gcd has a prime factor $p$ dividing $a - 1$, $a$ or $a + 1$. Collect the prime factors of those three numbers for about $30$ random elements, and for each candidate prime compute the cost $\sum \min(a_i \bmod p,\ p - a_i \bmod p)$ (just $p - a_i$ if $a_i < p$). Stop adding early once the cost passes the best so far.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& v : a) cin >> v;
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    set<long long> primes;
    auto addFactors = [&](long long v) {
        for (long long d = 2; d * d <= v; d++)
            if (v % d == 0) {
                primes.insert(d);
                while (v % d == 0) v /= d;
            }
        if (v > 1) primes.insert(v);
    };
    for (int t = 0; t < 30; t++) {
        long long v = a[rng() % n];
        for (long long w : {v - 1, v, v + 1})
            if (w >= 2) addFactors(w);
    }
    long long best = n;   // making everything even never costs more than n
    for (long long p : primes) {
        long long cost = 0;
        for (long long v : a) {
            cost += (v < p) ? p - v : min(v % p, p - v % p);
            if (cost >= best) break;
        }
        best = min(best, cost);
    }
    cout << best << '\n';
}
```

## Common mistakes
- Seeding with a constant (or not at all) on Codeforces: hackers can then build a test against your exact choices.
- Using `rand() % n`, which can return only up to $32767$ on Windows compilers.
- Too few tries: compute the failure probability and make it tiny, for example below $10^{-9}$ over all tests.
- Forgetting that `unordered_map` with the default hash is attackable; use a random hash.

## Problems
- [Ghd](https://codeforces.com/problemset/problem/364/D) Hard
- [Kuroni and the Punishment](https://codeforces.com/problemset/problem/1305/F) Hard
- [Sum of Two Values](https://cses.fi/problemset/task/1640) Easy
