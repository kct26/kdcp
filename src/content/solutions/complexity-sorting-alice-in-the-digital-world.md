---
name: Alice in the Digital World
url: https://open.kattis.com/problems/alicedigital
lesson: complexity-sorting
by: topalgo
---

**Idea.** The best segment is built around one occurrence of $m$: from it, extend to the left and to the right while the elements are larger than $m$, and stop at the first element that is at most $m$. Do this for every position holding $m$ and keep the largest sum, or $-1$ if $m$ never appears. Each element is added for at most the two occurrences of $m$ on its sides, so this is linear.

**Complexity.** $O(n)$ time per test.

*Explained from TopAlgo's code, shown below.*
