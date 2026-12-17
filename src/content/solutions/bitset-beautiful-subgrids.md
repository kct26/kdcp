---
name: Beautiful Subgrids
url: https://cses.fi/problemset/task/2137
lesson: bitset
by: topalgo
---

**Idea.** A subgrid with all four corners black is a pair of rows together with a pair of columns that are black in both rows. Store each row as a `bitset`. For every pair of rows, $c$ = `(row[i] & row[j]).count()` columns are black in both, giving $\frac{c(c-1)}{2}$ subgrids. The `popcnt` pragma makes `count()` use a single machine instruction per word.

**Complexity.** $O(n^3 / 64)$ time.

*Explained from TopAlgo's code, shown below.*
