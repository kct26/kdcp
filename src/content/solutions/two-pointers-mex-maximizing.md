---
name: MEX maximizing
url: https://codeforces.com/problemset/problem/1294/D
lesson: two-pointers
by: topalgo
---

**Idea.** Adding or subtracting $x$ keeps the remainder modulo $x$, and any number can be moved to any other number with the same remainder. So only the count of each remainder matters. The MEX never goes down, so keep it and try to raise it after each query: the value MEX can be made by an unused number with remainder $\mathrm{MEX} \bmod x$. While `cnt[mex % x] > 0`, use one and increase MEX.

**Complexity.** $O(q + x)$ time: MEX rises at most $q$ times in total.

*Explained from TopAlgo's code, shown below.*
