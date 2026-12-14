---
title: Covered Positions
session: 7
order: 3
lesson: bitset
---

You are given $n$ binary strings, each of length $m$. Answer $q$ queries: each query chooses some of the strings, and you must count the positions where at least one chosen string has the character 1.

## Input

The first line holds $T$. Each test case starts with a line holding $n$, $m$ and $q$. Each of the next $n$ lines holds one binary string of length $m$. Each of the next $q$ lines holds a query: a number $t$ followed by $t$ distinct indices of strings (from 1 to $n$).

## Output

For each query print the number of positions covered by a 1 in at least one chosen string.

## Constraints

- $1 \le T \le 3$
- $1 \le n \le 300, 1 \le m \le 4096, 1 \le q \le 20000$
- $1 \le t \le n$, and the sum of $t$ over the queries of one test case is at most $2 \cdot 10^5$

## Sample

```input
1
3 5 3
10010
01000
00011
2 1 2
2 1 3
1 2
```

```output
3
3
1
```

Strings 1 and 2 together have 1s at positions 1, 2 and 4. Strings 1 and 3 have 1s at positions 1, 4 and 5.

Store each string as a `bitset<4096>`. A query is then the OR of the chosen bitsets followed by `count()`, about $t \cdot \dfrac{4096}{64}$ operations. Checking every position against every chosen string costs $t \cdot m$ per query, $64$ times more.
