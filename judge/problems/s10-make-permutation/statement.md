---
title: Make a Permutation
session: 10
order: 3
lesson: sieve
---

You are given $n$ positive integers $a_1, \ldots, a_n$. A list of $n$ numbers is a **permutation** if every integer from $1$ to $n$ appears in it exactly once, in any order. For example $[3, 1, 4, 2]$ is a permutation, but $[1, 2, 2, 4]$ and $[1, 2, 3, 5]$ are not.

Before you start, choose one integer $k \ge 2$; it stays the same for the whole process. In one operation, pick a position $i$ where $a_i$ is divisible by $k$ and replace $a_i$ with $\dfrac{a_i}{k}$.

What is the smallest number of operations that turns $a$ into a permutation? If it cannot be done, print $-1$.

For example, for $a = [1, 4, 6, 8]$ choose $k = 2$: replace $6$ with $3$, $8$ with $4$, and one $4$ with $2$. The result $[1, 4, 3, 2]$ is a permutation, after $3$ operations.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the smallest number of operations, or $-1$.

## Constraints

- $1 \le T \le 24$
- $1 \le n \le 2 \cdot 10^5$
- $1 \le a_i \le 2 \cdot 10^5$

## Sample

```input
4
4
1 4 6 8
4
3 1 4 2
3
1 1 3
1
8
```

```output
3
0
-1
1
```

Each operation divides the product of the list by $k$. The final product is $n!$, so a solution with $C$ operations needs $\dfrac{a_1 a_2 \cdots a_n}{n!} = k^C$. Factorize this ratio with smallest prime factors: let $e_p$ be the exponent of the prime $p$ (the exponents in the $a_i$ minus the exponents in $1, 2, \ldots, n$). If some $e_p < 0$ the answer is $-1$; if all are $0$, the answer is $0$ when $a$ is already a permutation and $-1$ otherwise. Otherwise $C$ must divide every $e_p$, and then $k = \prod p^{e_p / C}$, so fewer operations means a larger $k$. Try the divisors $C$ of $g = \gcd(e_p)$ from small to large and stop at the first $k \le \max a_i$ that works.

To check one $k$: divide each $a_i$ by $k$ while it is divisible, giving a root $r$ (not divisible by $k$) and a count $e$, so $a_i = r \cdot k^e$. An element can only become $r, rk, rk^2, \ldots$, so elements with the same root must fill exactly the targets $r, rk, \ldots$ that are $\le n$. If there are $L$ such targets, there must be exactly $L$ elements with root $r$, and after sorting their counts in decreasing order, the $j$-th one (from $0$) must be at least $L - 1 - j$.
