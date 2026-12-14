---
title: Different Positions
session: 7
exam: 1
order: 5
lesson: bitset
---

You are given $n$ binary strings, each of length $m$. Answer $q$ queries $(u, v)$: how many positions have different characters in string $u$ and string $v$?

## Input

The first line holds $T$. Each test case starts with a line holding $n$, $m$ and $q$. The next $n$ lines hold the strings, and the next $q$ lines hold the queries $u$ and $v$.

## Output

For each query print the number of different positions on its own line.

## Constraints

- $1 \le T \le 10$
- $1 \le n \le 500$
- $1 \le m \le 4096$
- $1 \le q \le 10^5$
- $1 \le u, v \le n$

## Sample

```input
1
3 4 3
1010
1100
0011
1 2
1 3
2 3
```

```output
2
2
4
```

Store each string as a `bitset<4096>`. Two strings differ exactly where their XOR has a $1$, so a query is `(s[u] ^ s[v]).count()`, about $\dfrac{4096}{64} = 64$ word operations instead of up to $4096$ character comparisons.
