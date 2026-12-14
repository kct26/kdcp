---
title: Binary and Decimal
session: 8
order: 2
lesson: bit-manipulation
---

Process $q$ operations of two kinds:

- `1 s`: $s$ is a binary string. Print its value in decimal.
- `2 x`: $x$ is a non-negative decimal integer. Print it in binary.

Print every result without leading zeros; the number 0 is printed as the single digit 0.

## Input

The first line holds $T$. Each test case starts with a line holding $q$, followed by $q$ lines with one operation each.

## Output

For each operation print its result on its own line.

## Constraints

- $1 \le T \le 24$
- $1 \le q \le 10^4$
- $1 \le |s| \le 60$; $s$ contains only `0` and `1` and may start with zeros
- $0 \le x < 2^{60}$

## Sample

```input
2
4
1 1011
2 26
1 000
2 0
2
1 0110
2 1024
```

```output
11
11010
0
0
6
10000000000
```

Reading $s$ left to right, each new digit doubles the value so far and adds itself: `v = v * 2 + (c - '0')`. To print $x$, test bits 59 down to 0 with `x >> b & 1` and start writing from the first 1. Values reach $2^{60}$, so everything must be `long long`, and shifts must start from `1LL`, not `1`.
