---
name: Pairwise AND Sum
url: https://www.codechef.com/problems/AND
lesson: bit-manipulation
by: topalgo
---

**Idea.** Handle each bit on its own: a pair has bit $b$ in its AND only when both numbers have it. If $c$ numbers have bit $b$, then $\frac{c(c-1)}{2}$ pairs contribute $2^b$ each.

**Complexity.** $O(31 \cdot n)$ time.

*Explained from TopAlgo's code, shown below.*
