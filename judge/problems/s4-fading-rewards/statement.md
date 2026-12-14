---
title: Fading Rewards
session: 4
order: 3
lesson: heap
---

There are $n$ reward machines. Machine $i$ pays $b_i$ the first time you use it, and each use lowers its payout by $d_i$, but never below $0$. So its $j$-th use pays $\max\big(0,\ b_i - (j - 1) \cdot d_i\big)$.

You must make **exactly** $k$ uses in total, spread across the machines any way you like (a machine can be used many times, or never). Find the maximum total payout.

## Input

The first line holds $T$. Each test case has a line with $n$ and $k$, then $n$ lines, the $i$-th containing $b_i$ and $d_i$.

## Output

For each test case print the maximum total payout.

## Constraints

- $1 \le T \le 30$
- $1 \le n \le 2 \cdot 10^5$
- $0 \le k \le 2 \cdot 10^5$
- $0 \le b_i, d_i \le 10^9$

## Sample

```input
3
2 4
10 3
8 1
1 3
5 4
3 0
1 1
2 2
3 3
```

```output
32
6
0
```

In the first case the best uses pay 10, 8, 7 and 7.

Each machine's payouts never increase, so the $k$ largest payouts overall are always reachable. Pop the best machine from a max-heap $k$ times, then push it back with its next payout.
