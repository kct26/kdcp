---
name: KMIN
url: https://oj.vnoi.info/problem/kmin
lesson: heap
by: topalgo
---

**Idea.** Sort both arrays. The sums $a_i + b_j$ for a fixed $j$ increase with $i$, so start a min-heap with $a_1 + b_j$ for every $j$. Pop the smallest sum $k$ times and print it; after popping $a_i + b_j$, push $a_{i+1} + b_j$, the next sum in the same row.

**Complexity.** $O((m + k) \log m)$ time, plus sorting.

*Explained from TopAlgo's code, shown below.*
