---
title: Nearest Multiple to the Right
session: 10
order: 2
lesson: sieve
---

You are given $n$ integers $a_1, \ldots, a_n$. For every position $i$, find the smallest position $j$ with $i < j \le n$ such that $a_j$ is divisible by $a_i$. If there is no such $j$, the answer for $i$ is $-1$.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the $n$ answers on one line.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 10^5$
- $1 \le a_i \le 10^5$

## Sample

```input
2
7
2 3 4 6 2 12 5
1
1
```

```output
3 4 6 6 6 -1 -1
-1
```

Scanning to the right from every $i$ is $O(n^2)$. Go from right to left instead and keep `best[d]`: the smallest position seen so far, to the right of $i$, whose value is divisible by $d$. The answer for $i$ is `best[a[i]]`. Then position $i$ becomes the nearest one for every divisor of $a_i$, so set `best[d] = i` for each divisor $d$ of $a_i$. Build the divisor lists for all numbers up to $10^5$ once, with the same loop as the sieve: for each $d$, add $d$ to the list of every multiple of $d$. That is about $10^5 \ln 10^5 \approx 1.2 \cdot 10^6$ entries, and a number up to $10^5$ has at most $128$ divisors.
