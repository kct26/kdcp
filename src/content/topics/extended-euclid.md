---
title: Extended Euclidean Algorithm
summary: Solve a·x + b·y = gcd(a, b), and find modular inverses for any modulus.
---

Euclid's algorithm finds $g = \gcd(a, b)$. The **extended** version also finds integers $x, y$ with $ax + by = g$. That gives modular inverses when the modulus is not prime (where Fermat's $a^{p-2}$ does not work), and integer solutions of linear equations like $ax + by = c$.

## How it works

Since $\gcd(a, b) = \gcd(b, a \bmod b)$, solve the smaller problem first: $b x_1 + (a \bmod b) y_1 = g$. Writing $a \bmod b = a - \lfloor a / b \rfloor \cdot b$ and collecting terms gives $x = y_1$ and $y = x_1 - \lfloor a / b \rfloor y_1$. At the bottom, $b = 0$ and $a \cdot 1 + 0 \cdot 0 = a$.

```array
a: 30 18 12 6
b: 18 12 6 0
x: -1 1 0 1
y: 2 -1 1 0
hl 2:0 3:0
cap For $\gcd(30, 18)$: go right until $b = 0$, then fill $x, y$ from right to left. Result: $30 \cdot (-1) + 18 \cdot 2 = 6$.
```

## Operations

### `extgcd(a, b, x, y)`
Returns $g$ and sets $x, y$ with $ax + by = g$. The values stay small: $|x| \le b$ and $|y| \le a$. **Complexity:** $O(\log \min(a, b))$.

### `inverse(a, m)`
$a$ has an inverse modulo $m$ exactly when $\gcd(a, m) = 1$. Then $ax + my = 1$ gives $ax \equiv 1 \pmod m$, so the inverse is $x \bmod m$ (made non-negative). **Complexity:** $O(\log m)$.

```cpp
function<long long(long long, long long, long long&, long long&)> extgcd =
    [&](long long a, long long b, long long& x, long long& y) -> long long {
    if (b == 0) { x = 1, y = 0; return a; }
    long long x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1, y = x1 - (a / b) * y1;
    return g;
};
long long x, y, g = extgcd(30, 18, x, y);
cout << g << ' ' << x << ' ' << y << ' ';   // 6 -1 2
extgcd(3, 11, x, y);
cout << (x % 11 + 11) % 11 << '\n';         // 4: 3 * 4 = 12 = 1 (mod 11)
```

### `solve(a, b, c)`
There are integer solutions exactly when $g = \gcd(a, b)$ divides $c$. Scale the solution of $ax + by = g$ by $c / g$. All other solutions are $x + k \cdot \frac{b}{g}$, $y - k \cdot \frac{a}{g}$ for any integer $k$. **Complexity:** $O(\log \min(a, b))$.

## Example: Line
**Problem.** Find any integer point $(x, y)$ on the line $Ax + By + C = 0$ with $|x|, |y| \le 5 \cdot 10^{18}$, or print $-1$. $|A|, |B|, |C| \le 2 \cdot 10^9$ and $A^2 + B^2 > 0$.

**Idea.** Solve $Ax + By = -C$. Run `extgcd` on $|A|$ and $|B|$, then fix the signs. If $g$ does not divide $C$, there is no point. Otherwise multiply by $-C / g$: $|x_0| \le |B|$, so the result is at most $4 \cdot 10^{18}$ and fits.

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
    long long A, B, C, x, y;
    cin >> A >> B >> C;
    long long g = extgcd(llabs(A), llabs(B), x, y);
    if (A < 0) x = -x;
    if (B < 0) y = -y;
    if (C % g != 0) {
        cout << -1 << '\n';
        return 0;
    }
    cout << x * (-C / g) << ' ' << y * (-C / g) << '\n';
}
```

## Example: Modular Arithmetic
**Problem.** Several test cases, each with a modulus $n \le 4 \cdot 10^{18}$ and $t$ lines `x op y` with `op` one of `+ - * /`. Print each result modulo $n$; for a division by $y$ without an inverse, print $-1$. The input ends with `0 0`.

**Idea.** `+`, `-` and `*` are direct (`*` needs `__int128`, since the product reaches $1.6 \cdot 10^{37}$). Division multiplies by the inverse of $y$, which exists only if $\gcd(y, n) = 1$.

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
    long long n;
    int t;
    while (cin >> n >> t && n != 0) {
        while (t--) {
            long long x, y;
            char op;
            cin >> x >> op >> y;
            long long r;
            if (op == '+') r = (long long)(((__int128)x + y) % n);
            else if (op == '-') r = (long long)((((__int128)x - y) % n + n) % n);
            else if (op == '*') r = (long long)((__int128)x * y % n);
            else {
                long long inv, k;
                if (extgcd(y, n, inv, k) != 1) r = -1;
                else r = (long long)((__int128)x * ((inv % n + n) % n) % n);
            }
            cout << r << '\n';
        }
    }
}
```

## Common mistakes
- Using Fermat's $a^{m-2}$ as the inverse when $m$ is not prime.
- Forgetting that $x$ from `extgcd` may be negative: take `(x % m + m) % m`.
- Not checking that $g$ divides $c$ before scaling.
- Negative inputs: run the algorithm on absolute values and fix the signs afterwards.

## Problems
- [Line](https://codeforces.com/problemset/problem/7/C) Easy
- [Modular Arithmetic](https://open.kattis.com/problems/modulararithmetic) Medium
- [Exponentiation II](https://cses.fi/problemset/task/1712) Easy
