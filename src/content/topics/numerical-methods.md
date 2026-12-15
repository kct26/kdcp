---
title: Calculus & Numerical Methods
summary: Find roots, optimize and integrate with floating point when there is no closed formula.
---

Some answers are real numbers with no neat formula: the $x$ where a function reaches $0$, the point where it is smallest, or the area under a curve. **Numerical methods** get as close as needed by repeating a simple step. The answer only has to be correct to about $10^{-6}$, so a fixed number of steps is enough.

## How it works

**Bisection** halves an interval that contains the answer at every step: after $100$ steps it is $2^{100}$ times smaller, far below any rounding error.

```array
step: 0 1 2 3 4
lo: 1 1 1.25 1.375 1.375
hi: 2 1.5 1.5 1.5 1.4375
hl 1:4 2:4
cap Finding $\sqrt 2$: test the middle $m$; if $m^2 > 2$ the answer is left of $m$ (move $\mathit{hi}$), otherwise right of it (move $\mathit{lo}$).
```

## Steps

### Bisection on real numbers
For a monotone condition, keep `lo` and `hi` and halve the interval a fixed number of times (for example $100$) instead of looping `while (hi - lo > eps)`, which may never stop because of rounding. **Complexity:** $O(\text{steps})$ evaluations.

```cpp
double lo = 1, hi = 2;
for (int it = 0; it < 100; it++) {
    double m = (lo + hi) / 2;
    if (m * m > 2) hi = m;
    else lo = m;
}
cout << fixed << setprecision(6) << lo << '\n';   // 1.414214
```

### Ternary search
For a function that first decreases and then increases, compare two points at thirds of the interval and drop the third that cannot hold the minimum. **Complexity:** $O(\log)$ steps, each with $2$ evaluations.

### Newton's method
To solve $f(x) = 0$, jump to where the tangent line crosses $0$: $x \leftarrow x - \frac{f(x)}{f'(x)}$. Near the answer, the number of correct digits roughly doubles each step, but a bad start can go wrong. **Complexity:** a few steps.

### Simpson's rule
To integrate $f$ over $[a, b]$, split it into $n$ (even) parts of width $h$ and use

$$
\int_a^b f \approx \frac{h}{3}\big(f(x_0) + 4f(x_1) + 2f(x_2) + 4f(x_3) + \cdots + 4f(x_{n-1}) + f(x_n)\big).
$$

The error shrinks like $h^4$, so a few thousand parts are usually plenty. **Complexity:** $O(n)$ evaluations.

```cpp
auto simpson = [](function<double(double)> f, double a, double b, int n) {
    double h = (b - a) / n, s = f(a) + f(b);
    for (int i = 1; i < n; i++) s += f(a + i * h) * (i % 2 ? 4 : 2);
    return s * h / 3;
};
double newton = 1;
for (int it = 0; it < 6; it++) newton -= (newton * newton - 2) / (2 * newton);   // f(x) = x*x - 2
cout << fixed << setprecision(6) << simpson([](double x) { return sin(x); }, 0, acos(-1.0), 1000) << ' ' << newton << '\n';   // 2.000000 1.414214
```

## Example: Little Pony and Expected Maximum
**Problem.** A die with $m$ faces is thrown $n$ times ($m, n \le 10^5$). Find the expected value of the largest result.

**Idea.** The maximum is at most $k$ with probability $\left(\frac{k}{m}\right)^n$, so it equals $k$ with probability $\left(\frac{k}{m}\right)^n - \left(\frac{k-1}{m}\right)^n$. Summing $k$ times that simplifies to $m - \sum_{k=1}^{m-1} \left(\frac{k}{m}\right)^n$. Use `pow` on numbers below $1$; computing $k^n$ directly would overflow. $O(m \log n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;
    double answer = m;
    for (int k = 1; k < m; k++) answer -= pow((double)k / m, n);
    printf("%.12f\n", answer);
}
```

## Example: Weakness and Poorness
**Problem.** Given $n \le 2 \cdot 10^5$ integers ($|a_i| \le 10^4$), choose a real $x$ that minimizes the **weakness** of the sequence $a_1 - x, \ldots, a_n - x$: the largest absolute value of a sum of consecutive elements.

**Idea.** For a fixed $x$, the weakness is the larger of the maximum subarray sum and minus the minimum subarray sum (Kadane's algorithm). As $x$ grows the first part decreases and the second increases, so the weakness first falls and then rises: ternary search over $x \in [-10^4, 10^4]$ with $100$ steps. $O(100 \cdot n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<double> a(n);
    for (auto& v : a) scanf("%lf", &v);
    auto weakness = [&](double x) {
        double best = 0, worst = 0, curMax = 0, curMin = 0;
        for (double v : a) {
            curMax = max(v - x, curMax + v - x);
            curMin = min(v - x, curMin + v - x);
            best = max(best, curMax);
            worst = min(worst, curMin);
        }
        return max(best, -worst);
    };
    double lo = -10000, hi = 10000;
    for (int it = 0; it < 100; it++) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (weakness(m1) < weakness(m2)) hi = m2;
        else lo = m1;
    }
    printf("%.6f\n", weakness((lo + hi) / 2));
}
```

## Common mistakes
- Stopping on `hi - lo > eps` with a tiny `eps`: rounding can make it loop forever; use a fixed number of steps.
- Ternary search on a function that is flat in places or has several minima.
- Computing $k^n$ or $\binom{n}{k}$ directly in `double`, which overflows; work with ratios or logarithms.
- Printing with too few digits: use `printf("%.9f")` or `setprecision`.

## Problems
- [Weakness and Poorness](https://codeforces.com/problemset/problem/578/C) Medium
- [Little Pony and Expected Maximum](https://codeforces.com/problemset/problem/453/A) Easy
- [Restorer Distance](https://codeforces.com/problemset/problem/1355/E) Medium
