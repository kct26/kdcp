---
name: Minimum Loss
url: https://www.hackerrank.com/challenges/minimum-loss/problem
lesson: set-multiset
by: topalgo
---

**Idea.** You buy in an earlier year and sell later at a lower price. Go through the years and keep the earlier prices in a `set`. For the price $p_i$ of this year, the best earlier buying price is the smallest one that is still larger than $p_i$, found with `upper_bound(p_i)`; the loss is that price minus $p_i$. Then insert $p_i$.

**Complexity.** $O(n \log n)$ time.

*Explained from TopAlgo's code, shown below.*
