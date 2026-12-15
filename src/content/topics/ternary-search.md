---
title: Ternary Search
summary: Find the lowest (or highest) point of a function that goes down and then up.
---

Some functions first decrease and then increase, like a valley; this is called **unimodal**. Binary search does not apply, because the function is not monotonic, but comparing two inner points still tells you which part cannot hold the minimum. **Ternary search** throws away a third of the range each step.

## How it works

Take two points $m_1 < m_2$ inside $[lo, hi]$. If $f(m_1) < f(m_2)$, the minimum cannot be right of $m_2$: there the function is already going up. Otherwise it cannot be left of $m_1$. Either way a third of the range is gone, so about $\log_{3/2}$ of the range steps are needed.

```array
x: 0 1 2 3 4 5 6 7 8
f: 16 9 4 1 0 1 4 9 16
ptr 2 m1
ptr 5 m2
dim 0 1 2
cap $f(x) = (x - 4)^2$ on $[0, 8]$: $f(m_1) = 4 > f(m_2) = 1$, so the minimum is not at $m_1$ or left of it. Positions $0$ to $2$ are dropped.
```

The function must be **strictly** decreasing then strictly increasing. If it has a flat part away from the minimum, $f(m_1) = f(m_2)$ does not tell you which side to drop.

## Steps

### On integers
While the range has more than two values, compare $f(m_1)$ and $f(m_2)$ and drop a third. Then check the few values left by hand. **Complexity:** $O(\log n)$ evaluations of $f$.

```cpp
auto f = [](long long x) { return (x - 37) * (x - 37) + 5; };
long long lo = 0, hi = 1000;
while (hi - lo > 2) {
    long long m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
    if (f(m1) < f(m2)) hi = m2 - 1;   // the minimum is not right of m2
    else lo = m1 + 1;                 // the minimum is not left of m1
}
long long best = lo;
for (long long x = lo; x <= hi; x++)
    if (f(x) < f(best)) best = x;
cout << best << ' ' << f(best) << '\n';   // 37 5
```

### On real numbers
Repeat a fixed number of times (100 is plenty), because the range never becomes exactly empty. **Complexity:** $O(\text{iterations})$ evaluations of $f$.

```cpp
auto f = [](double x) { return (x - 1.5) * (x - 1.5) + 2; };
double lo = -10, hi = 10;
for (int it = 0; it < 100; it++) {
    double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
    if (f(m1) < f(m2)) hi = m2;
    else lo = m1;
}
printf("%.4f\n", lo);   // 1.5000
```

### On integers with binary search
On integers, $f(x) < f(x + 1)$ is false and then true (the function starts going up after the minimum). So you can binary search for the first $x$ with $f(x) < f(x + 1)$. **Complexity:** $O(\log n)$.

```cpp
auto f = [](long long x) { return (x - 37) * (x - 37) + 5; };
long long lo = -1, hi = 1000;   // the first x in [0, 1000] where f starts to rise
while (hi - lo > 1) {
    long long mid = (lo + hi) / 2;
    if (f(mid) < f(mid + 1)) hi = mid;
    else lo = mid;
}
cout << hi << '\n';   // 37
```

## Example: Stick Lengths
**Problem.** Make $n$ sticks the same length; changing a length by $1$ costs $1$. Find the smallest total cost.

**Idea.** The cost of target length $x$ is $f(x) = \sum |p_i - x|$, a sum of V-shaped functions, which is again V-shaped (it can be flat at the bottom, but only at the minimum). So ternary search over $x$ from $1$ to $10^9$ works, with $O(n)$ per evaluation. (Sorting and taking the median also works, see the lesson on sorting.)

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> p(n);
    for (auto& x : p) cin >> x;
    auto cost = [&](long long x) {
        long long c = 0;
        for (long long v : p) c += abs(v - x);
        return c;
    };
    long long lo = 1, hi = 1000000000;
    while (hi - lo > 2) {
        long long m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (cost(m1) <= cost(m2)) hi = m2;
        else lo = m1;
    }
    long long best = LLONG_MAX;
    for (long long x = lo; x <= hi; x++) best = min(best, cost(x));
    cout << best << '\n';
}
```

## Example: Weakness and Poorness
**Problem.** Given $a_1, \ldots, a_n$, choose a real number $x$ and subtract it from every element. The weakness is the largest absolute sum of a contiguous segment. Choose $x$ to make it as small as possible.

**Idea.** For a fixed $x$, the weakness is $\max$ of (largest segment sum) and $-$(smallest segment sum) of $a_i - x$, which Kadane's algorithm finds in $O(n)$. As $x$ grows, the largest segment sum goes down and the negated smallest goes up, so their maximum is V-shaped: ternary search on real $x$ in $[-10^4, 10^4]$ with $100$ iterations.

```cpp
#include <bits/stdc++.h>
using namespace std;

int n;
vector<double> a;

double weakness(double x) {
    double best = 0, cur1 = 0, cur2 = 0;   // largest and smallest segment sums ending here
    for (double v : a) {
        cur1 = max(v - x, cur1 + v - x);
        cur2 = min(v - x, cur2 + v - x);
        best = max({best, cur1, -cur2});
    }
    return best;
}

int main() {
    cin >> n;
    a.resize(n);
    for (auto& v : a) cin >> v;
    double lo = -1e4, hi = 1e4;
    for (int it = 0; it < 100; it++) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (weakness(m1) < weakness(m2)) hi = m2;
        else lo = m1;
    }
    printf("%.10f\n", weakness((lo + hi) / 2));
}
```

## Common mistakes
- Using ternary search on a function with flat parts away from the minimum: it can drop the wrong side.
- Looping `while (lo < hi)` on real numbers: it may never stop. Use a fixed number of iterations.
- On integers, stopping with a range of several values and not checking all of them.
- Not checking that the function is really unimodal; draw it for a small case first.

## Problems
- [Stick Lengths](https://cses.fi/problemset/task/1074) Easy
- [Weakness and Poorness](https://codeforces.com/problemset/problem/578/C) Medium
- [Restorer Distance](https://codeforces.com/problemset/problem/1355/E) Hard
