---
title: Bit Manipulation
summary: Treat an integer as a row of bits, or as a small set, with one-step operations.
---

Every integer is stored in binary: a row of bits, each $0$ or $1$. Operators like `&`, `|`, `^` and shifts change all the bits at once in a single step. Use them to read or change single bits, to store a small set in one integer, and to loop over all subsets.

## How it works

Bit $i$ (counted from the right, starting at $0$) is worth $2^i$. For example $13 = 8 + 4 + 1 = 1101_2$: bits $0$, $2$ and $3$ are $1$. An integer with $n$ bits can stand for a **subset** of $\{0, 1, \ldots, n - 1\}$: bit $i$ is $1$ when $i$ is in the subset.

```array
bit: 3 2 1 0
x: 1 1 0 1
hl 1:0 1:1 1:3
cap $13 = 1101_2$. Bits $3, 2, 0$ are $1$, so as a set $13$ is $\{0, 2, 3\}$.
```

**Decimal to binary.** While $n > 0$, write down $n \bmod 2$ (odd gives $1$, even gives $0$) and replace $n$ by $\lfloor n / 2 \rfloor$. The bits come out from the lowest to the highest, so read them backwards.

```array
n: 123 61 30 15 7 3 1
bit: 1 1 0 1 1 1 1
cap $123 = 1111011_2$: the bits found are $1, 1, 0, 1, 1, 1, 1$, read from right to left.
```

**Binary to decimal.** Add $2^i$ for every bit $i$ that is $1$: $1011001_2 = 2^0 + 2^3 + 2^4 + 2^6 = 89$. The same two rules work in any base: in base $3$, $89 = 10022_3$, and in base $7$, $89 = 155_7$.

**Comparing.** Without leading zeros, a binary number with more bits is bigger. With the same number of bits, compare from the left: the first different bit decides, so $1101001_2 < 1101100_2$.

**Sizes.** An `int` has $32$ bits and holds $-2^{31}$ to $2^{31} - 1$; an `unsigned int` uses the same $32$ bits for $0$ to $2^{32} - 1$; a `long long` has $64$ bits, from $-2^{63}$ to $2^{63} - 1$.

```cpp
auto toBase = [](long long n, int base) {
    string s;
    while (n > 0) s += char('0' + n % base), n /= base;
    reverse(s.begin(), s.end());
    return s.empty() ? string("0") : s;
};
auto fromBase = [](string s, int base) {
    long long n = 0;
    for (char c : s) n = n * base + (c - '0');
    return n;
};
cout << toBase(123, 2) << ' ' << fromBase("1011001", 2) << ' ' << toBase(89, 3) << ' ' << toBase(89, 7) << '\n';
// 1111011 89 10022 155
```

The operators work on each bit position separately:

| `a` | `b` | `a & b` | `a \| b` | `a ^ b` |
| --- | --- | --- | --- | --- |
| $0$ | $0$ | $0$ | $0$ | $0$ |
| $0$ | $1$ | $0$ | $1$ | $1$ |
| $1$ | $0$ | $0$ | $1$ | $1$ |
| $1$ | $1$ | $1$ | $1$ | $0$ |

```array
46: 0 1 0 1 1 1 0
73: 1 0 0 1 0 0 1
&: 0 0 0 1 0 0 0
|: 1 1 0 1 1 1 1
^: 1 1 0 0 1 1 1
hl 2:3
cap $46 \mathbin{\&} 73 = 8$ (only bit $3$ is $1$ in both), $46 \mathbin{|} 73 = 111$ and $46 \oplus 73 = 103$.
```

## Operations

### `a & b`, `a | b`, `a ^ b`
AND, OR and XOR of every bit position at once, as in the table above. **Complexity:** $O(1)$.

```cpp
int a = 46, b = 73;
cout << (a & b) << ' ' << (a | b) << ' ' << (a ^ b) << '\n';   // 8 111 103
```

### `x << k` / `x >> k`
Shifting left by $k$ moves every bit $k$ places up, which multiplies by $2^k$. Shifting right by $k$ moves them down and drops the lowest $k$ bits, which divides by $2^k$ and rounds down (for non-negative `x`). **Complexity:** $O(1)$.

```cpp
int x = 9;                                   // 1001
cout << (x << 2) << ' ' << (x >> 2) << '\n';   // 36 2: 100100 and 10
```

### `x >> i & 1`
Reads bit `i` of `x`: shift it to position $0$, then keep only that bit. **Complexity:** $O(1)$.

```cpp
int x = 13;   // 1101
cout << (x >> 0 & 1) << (x >> 1 & 1) << (x >> 2 & 1) << '\n';   // 101
```

### `x | (1 << i)` / `x & ~(1 << i)` / `x ^ (1 << i)`
Sets bit `i` to $1$, clears it to $0$, or flips it. `1 << i` is the number with only bit `i` on; use `1LL << i` when `i` can be $31$ or more. **Complexity:** $O(1)$.

```cpp
int x = 13;                          // 1101
cout << (x | (1 << 1)) << ' '        // 15 = 1111
     << (x & ~(1 << 2)) << ' '       // 9  = 1001
     << (x ^ (1 << 0)) << '\n';      // 12 = 1100
```

### `x & -x` / `x & (x - 1)`
`x & -x` keeps only the lowest $1$ bit; `x & (x - 1)` removes it. A number is a power of two exactly when `x > 0 && (x & (x - 1)) == 0`. **Complexity:** $O(1)$.

```cpp
int x = 12;                                         // 1100
cout << (x & -x) << ' ' << (x & (x - 1)) << '\n';   // 4 8
cout << ((16 & 15) == 0) << '\n';                   // 1: 16 is a power of two
```

### `__builtin_popcount(x)` and friends
`__builtin_popcount(x)` counts the $1$ bits, `__builtin_ctz(x)` counts the zeros at the end (the position of the lowest $1$), and `__lg(x)` is the position of the highest $1$. Add `ll` (`__builtin_popcountll`) for `long long`. `ctz` is undefined for $x = 0$. **Complexity:** $O(1)$.

```cpp
int x = 40;   // 101000
cout << __builtin_popcount(x) << ' ' << __builtin_ctz(x) << ' ' << __lg(x) << '\n';   // 2 3 5
```

### `for (int mask = 0; mask < (1 << n); mask++)`
Loops over all $2^n$ subsets of $n$ items; inside, `mask >> i & 1` tells whether item `i` is chosen. **Complexity:** $O(2^n \cdot n)$ when you look at every item of every subset.

```cpp
int n = 3;
for (int mask = 0; mask < (1 << n); mask++) {
    cout << '{';
    for (int i = 0; i < n; i++)
        if (mask >> i & 1) cout << i;
    cout << "} ";
}
// {} {0} {1} {01} {2} {02} {12} {012}
```

### `a ^ a == 0`
`a ^ a = 0`, `a ^ 0 = a`, and the order does not matter. So XOR-ing a value twice cancels it, and the XOR of a range is `pre[r] ^ pre[l - 1]` with prefix XORs. **Complexity:** $O(1)$ per use.

```cpp
int a = 6, b = 11;
cout << (a ^ b ^ b) << '\n';   // 6: b cancels
vector<int> v = {3, 5, 6};     // prefix XOR: 0 3 6 0
cout << (3 ^ 5 ^ 6) << '\n';   // 0
```

## Example: Apple Division
**Problem.** Split $n \le 20$ apples with weights $p_i$ into two groups so that the difference of the group weights is as small as possible.

**Idea.** Every split is a subset (the apples in group one), so try all $2^n$ masks. For each mask add the weights of the chosen apples; the other group weighs `total - sum`. With $n = 20$ that is about $2^{20} \cdot 20 \approx 2 \cdot 10^7$ steps. Use `long long`: weights go up to $10^9$.

```array
bit: 3 2 1 0
mask: 1 0 1 0
p: 2 7 3 5
hl 1:0 1:2 2:0 2:2
cap Weights $5, 3, 7, 2$ (apple $0$ on the right). Mask $1010_2$ chooses apples $1$ and $3$: $3 + 2 = 5$ against $5 + 7 = 12$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> p(n);
    long long total = 0;
    for (auto& x : p) cin >> x, total += x;
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        long long sum = 0;
        for (int i = 0; i < n; i++)
            if (mask >> i & 1) sum += p[i];
        best = min(best, abs(total - 2 * sum));
    }
    cout << best << '\n';
}
```

## Example: Maximal AND
**Problem.** Given $n$ numbers below $2^{31}$, you may do at most $k$ operations; one operation sets one bit of one number to $1$. Make the AND of all numbers as large as possible.

**Idea.** A higher bit is worth more than all lower bits together ($2^i > 2^{i-1} + \ldots + 1$), so decide the bits from bit $30$ down to bit $0$. Bit $i$ is on in the AND only if it is on in every number; turning it on costs the number of numbers where it is $0$. If that cost fits in the remaining $k$, pay it and set the bit. This is $O(31 \cdot n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        int ans = 0;
        for (int b = 30; b >= 0; b--) {
            int missing = 0;
            for (int x : a)
                if (!(x >> b & 1)) missing++;
            if (missing <= k) {
                k -= missing;
                ans |= 1 << b;
            }
        }
        cout << ans << '\n';
    }
}
```

## Common mistakes
- Forgetting brackets: `x & 1 == 0` means `x & (1 == 0)`. Write `(x & 1) == 0`.
- `1 << 31` or `1 << 40` overflows an `int`. Use `1LL << i`.
- Using `__builtin_popcount` on a `long long`: use `__builtin_popcountll`.
- Looping over $2^n$ subsets with $n$ around $30$: $10^9$ subsets is too slow.

## Problems
- [Maximal AND](https://codeforces.com/problemset/problem/1669/H) Easy
- [Rock and Lever](https://codeforces.com/problemset/problem/1420/B) Easy
- [Take a Guess](https://codeforces.com/problemset/problem/1556/D) Medium
- [Renako Amaori and XOR Game (hard version)](https://codeforces.com/problemset/problem/2171/C2) Medium
- [Orarray](https://oj.vnoi.info/problem/bedao_m26_b) Medium
- [Raising Bacteria](https://codeforces.com/problemset/problem/579/A) Easy
- [Apple Division](https://cses.fi/problemset/task/1623) Easy
- [Petr and a Combination Lock](https://codeforces.com/problemset/problem/1097/B) Easy
- [Gray Code](https://cses.fi/problemset/task/2205) Medium
- [Range Xor Queries](https://cses.fi/problemset/task/1650) Easy
- [Pairwise AND Sum](https://www.codechef.com/problems/AND) Medium
