---
title: Increasing Split
session: 7
exam: 1
order: 6
lesson: set-multiset
---

You are given a list $a$ of $n$ integers. Split all its elements into as few subsequences as possible, so that every element belongs to exactly one subsequence and every subsequence is **strictly increasing** (each element is bigger than the one before it). Print the smallest possible number of subsequences.

## Input

The first line holds $T$. Each test case has a line with $n$, then a line with $a_1, \ldots, a_n$.

## Output

For each test case print the smallest number of subsequences.

## Constraints

- $1 \le T \le 10$
- $1 \le n \le 2 \cdot 10^5$
- $-10^6 \le a_i \le 10^6$

## Sample

```input
1
5
3 1 2 4 2
```

```output
3
```

One way is $[3, 4]$, $[1, 2]$ and $[2]$.

Go through the list and keep, in a `multiset`, the last element of every subsequence started so far. A new value $x$ should extend the subsequence whose last element is the **largest one still smaller than** $x$, which keeps the smaller ends free for smaller values later. Find it with `lower_bound(x)` and step one back; if there is none, $x$ starts a new subsequence. Equal ends can occur, which is why it must be a `multiset`, not a `set`.
