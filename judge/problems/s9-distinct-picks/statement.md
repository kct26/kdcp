---
title: Distinct Picks
session: 9
order: 1
lesson: two-pointers
---

You are given $n$ segments of integers $[l_i, r_i]$ with $1 \le l_i \le r_i \le n$. Pick exactly one integer from each segment so that all $n$ picked integers are different. Is it possible?

## Input

The first line holds $T$. Each test case starts with a line holding $n$, then $n$ lines, the $i$-th containing $l_i$ and $r_i$.

## Output

For each test case print `YES` if such a choice exists, and `NO` otherwise.

## Constraints

- $1 \le T \le 30$
- $1 \le n \le 2 \cdot 10^5$
- $1 \le l_i \le r_i \le n$

## Sample

```input
2
4
1 2
2 3
1 4
3 4
4
1 1
1 1
1 4
2 4
```

```output
YES
NO
```

In the first case we can pick $1, 2, 4, 3$. In the second case both of the first two segments only contain $1$.

Walk through the numbers $x = 1, 2, \ldots, n$ and give each one to a segment that already started. The best segment to serve is the one that **ends soonest**, because the others can still wait. Keep the right ends of the started segments in a min-heap: at $x$, add the segments starting at $x$, then take the smallest right end $r$. If $r < x$, that segment can no longer be served, so the answer is `NO`. If some segment is still waiting after $x = n$, the answer is also `NO`.
