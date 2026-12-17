---
title: Close Multiples
session: 10
order: 1
lesson: sieve
---

You are given $n$ integers $a_1, \ldots, a_n$ and an integer $k$. First choose an integer $d \ge 2$. Then choose some elements of the list so that:

- every chosen element is divisible by $d$;
- the largest chosen element minus the smallest chosen element is at most $k$.

Each position can be chosen at most once, and the chosen positions do not have to be next to each other. What is the largest number of elements you can choose? If no element can be chosen, the answer is $0$.

## Input

The first line holds $T$. Each test case has a line with $n$ and $k$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the largest number of elements you can choose.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 10^5$
- $1 \le a_i \le 10^5$
- $0 \le k \le 10^5$

## Sample

```input
2
7 4
2 4 6 6 7 9 12
1 0
1
```

```output
4
0
```

In the first case choose $d = 2$ and the elements `2 4 6 6`. In the second case $1$ is not divisible by any $d \ge 2$.

Fix $d$. The values divisible by $d$ are $d, 2d, 3d, \ldots$, so count how many times each value appears with `cnt[v]` and walk over the multiples of $d$ in increasing order. The chosen values must fit in a window of width $k$, so keep a sliding window over the multiples: add `cnt[v]` for the new multiple $v$, and drop multiples from the left while $v - \text{left} > k$. Trying every $d$ from $2$ to the largest value $M$ visits $\dfrac{M}{2} + \dfrac{M}{3} + \ldots \approx M \ln M$ multiples, the same sum as in the sieve.
