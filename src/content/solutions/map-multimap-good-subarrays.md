---
name: Good Subarrays
url: https://codeforces.com/problemset/problem/1398/C
lesson: map-multimap
by: topalgo
---

**Idea.** A segment is good when the sum of its digits equals its length, that is when the sum of $(d_i - 1)$ over it is $0$. With prefix sums $p_i - i$, the segment $(l, r]$ is good exactly when $p_l - l = p_r - r$. Count equal values with a `map`, starting with one zero for the empty prefix.

**Complexity.** $O(n \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
