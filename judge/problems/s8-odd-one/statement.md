---
title: The Odd One Out
session: 8
order: 6
lesson: bit-manipulation
---

You are given $n$ non-negative integers $a_1, \ldots, a_n$. Exactly one value appears an odd number of times; every other value appears an even number of times. Find that value.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the value that appears an odd number of times.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 2 \cdot 10^5$, and the sum of $n$ over all test cases is at most $2 \cdot 10^5$
- $0 \le a_i \le 10^{18}$
- Exactly one value appears an odd number of times.

## Sample

```input
2
5
4 7 4 7 7
3
1000000000000000000 5 5
```

```output
7
1000000000000000000
```

XOR all the numbers together. Since $x \oplus x = 0$ and XOR can be done in any order, every value that appears an even number of times cancels out, and only the odd one is left. Values go up to $10^{18}$, so read and XOR them as `long long`. This needs no sorting and no `map`.
