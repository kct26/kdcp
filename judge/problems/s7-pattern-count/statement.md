---
title: Pattern Count
session: 7
order: 2
lesson: bitset
---

You are given a binary string $s$ of length $n$ and a binary string $t$ of length $k$. Count the positions $l$ ($1 \le l \le n - k + 1$) where the piece $s[l \ldots l + k - 1]$ is exactly equal to $t$.

## Input

The first line holds $T$. Each test case has a line with $n$ and $k$, a line with the string $s$ and a line with the string $t$.

## Output

For each test case print the number of positions where $t$ appears in $s$.

## Constraints

- $1 \le T \le 10$
- $1 \le k \le n \le 10^5$, and the sum of $n$ over all test cases is at most $10^5$
- $s$ and $t$ contain only the characters 0 and 1

## Sample

```input
2
8 3
11011011
011
5 5
10101
10100
```

```output
2
0
```

In the first case $t =$ `011` starts at positions 3 and 6. Matches may overlap.

Keep a bitset `ok` where bit $l$ means "the piece starting at $l$ still matches". Start with every bit set; for each $j$, keep only the starts $l$ where $s[l + j] = t[j]$, which is `ok &= one >> j` (or `zero >> j`), where `one` and `zero` mark the positions of 1s and 0s in $s$. That is $k$ shifts of an $n$-bit bitset, about $\dfrac{n \cdot k}{64}$ operations. Comparing character by character can take up to $n \cdot k$ steps, which is large when $k$ is about $\dfrac{n}{2}$ and almost every window nearly matches.
