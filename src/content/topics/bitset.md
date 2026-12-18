---
title: Bitset
summary: Pack 64 true/false values into one machine word, for a 64 times faster loop.
---

A `bitset<N>` is an array of `N` bits (each $0$ or $1$). The computer handles $64$ bits in one instruction, so AND, OR, XOR, shifts and counting over the whole bitset take $\dfrac{N}{64}$ steps instead of $N$. Use it to speed up loops over sets of true/false values: subset sums, reachability, comparing sets.

## How it works

The bits are stored in blocks of $64$. An operation like `a & b` works block by block, so for $N = 4096$ it takes $64$ steps instead of $4096$. The size `N` must be a constant known when compiling.

```array
index 0
a: 1 0 1 1 0 0 1 0
b: 1 1 0 1 0 1 1 0
a&b: 1 0 0 1 0 0 1 0
hl 2:0 2:3 2:6
cap `a & b` keeps the positions that are $1$ in both. `(a & b).count()` is $3$.
```

## Operations

### `bitset<N> b`
Declares `N` bits, all $0$; it takes only $\dfrac{N}{8}$ bytes of memory. It can also be built from a string of `0`s and `1`s; the **last** character of the string is bit $0$. **Complexity:** $O\left(\dfrac{N}{64}\right)$.

```cpp
bitset<8> a;                  // 00000000
bitset<8> b(string("1011"));  // 00001011: bit 0 and bit 1 are 1
cout << b << ' ' << b[0] << b[2] << '\n';   // 00001011 10
```

### `b[i]`, `b.set(i)`, `b.reset(i)`, `b.flip(i)`
Read bit `i`, set it to $1$, set it to $0$, or flip it. Without an argument, `b.set()`, `b.reset()` and `b.flip()` change every bit. **Complexity:** $O(1)$.

```cpp
bitset<8> b;
b.set(1);
b[3] = 1;
b.flip(1);
cout << b << '\n';   // 00001000
```

### `b.count()`, `b.any()`, `b.none()`
The number of $1$ bits, whether there is any, and whether there is none. **Complexity:** $O\left(\dfrac{N}{64}\right)$.

```cpp
bitset<8> b(string("10110"));
cout << b.count() << ' ' << b.any() << ' ' << b.none() << '\n';   // 3 1 0
```

### `a & b`, `a | b`, `a ^ b`, `~a`
AND, OR, XOR and NOT, bit by bit. The forms `a &= b` and so on change `a` in place. **Complexity:** $O\left(\dfrac{N}{64}\right)$.

```cpp
bitset<8> a(string("1100")), b(string("1010"));
cout << (a & b) << ' ' << (a | b) << ' ' << (a ^ b) << '\n';
// 00001000 00001110 00000110
```

### `b << k`, `b >> k`
Shift every bit up or down by `k` positions; bits that fall off are lost and new ones are $0$. `b << k` moves bit `i` to bit `i + k`. **Complexity:** $O\left(\dfrac{N}{64}\right)$.

```cpp
bitset<8> b(string("101"));      // bits 0 and 2
cout << (b << 2) << ' ' << (b >> 1) << '\n';   // 00010100 00000010
```

## Example: Money Sums
**Problem.** There are $n \le 100$ coins with values $x_i \le 1000$. Print every sum that can be made with some of the coins.

**Idea.** Let bit $s$ of `dp` be $1$ if the sum $s$ can be made. At first only $0$ can be made. Adding a coin of value $x$: every sum $s$ that could be made can now also become $s + x$. That is `dp |= dp << x`: one shift and one OR. With sums up to $10^5$, each coin costs about $\dfrac{10^5}{64}$ steps.

```array
index 0
before: 1 0 1 0 0 0 0
shift: 0 0 0 1 0 1 0
after: 1 0 1 1 0 1 0
hl 2:3 2:5
cap Coins $\{2\}$ give sums $\{0, 2\}$. Adding a coin $3$: `dp << 3` gives $\{3, 5\}$, and the OR gives $\{0, 2, 3, 5\}$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    bitset<100001> dp;
    dp[0] = 1;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        dp |= dp << x;
    }
    cout << dp.count() - 1 << '\n';   // do not count the empty sum 0
    for (int s = 1; s <= 100000; s++)
        if (dp[s]) cout << s << ' ';
    cout << '\n';
}
```

## Example: Beautiful Subgrids
**Problem.** An $n \times n$ grid ($n \le 3000$) has black and white cells. Count the subgrids whose four corners are all black.

**Idea.** A subgrid is fixed by two rows and two columns. For two rows $i$ and $j$, let $c$ be the number of columns where both rows are black; any two of those columns work, so they add $\dfrac{c(c - 1)}{2}$. Store each row as a bitset: $c$ is `(row[i] & row[j]).count()`. There are about $\dfrac{n^2}{2}$ pairs of rows and each costs $\dfrac{n}{64}$ steps, roughly $2 \cdot 10^8$ simple steps in total.

```cpp
#include <bits/stdc++.h>
using namespace std;

bitset<3000> row[3000];

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < n; j++)
            if (s[j] == '1') row[i][j] = 1;
    }
    long long ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            long long c = (row[i] & row[j]).count();
            ans += c * (c - 1) / 2;
        }
    cout << ans << '\n';
}
```

## Common mistakes
- Using a size that is not a compile-time constant: `bitset<n>` with a variable `n` does not compile.
- Reading a string into a bitset and forgetting that the last character is bit $0$.
- Declaring a huge bitset inside `main`: put large bitsets (or arrays of them) outside, as globals.
- Shifting the wrong way: `dp << x` moves sum $s$ to $s + x$.

## Problems
- [Beautiful Subgrids](https://cses.fi/problemset/task/2137) Medium
- [Money Sums](https://cses.fi/problemset/task/1745) Easy
- [Reachable Nodes](https://cses.fi/problemset/task/2138) Medium
- [Alex and a TV Show](https://codeforces.com/problemset/problem/1097/F) Hard
