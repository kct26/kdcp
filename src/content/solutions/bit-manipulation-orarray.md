---
name: Orarray
url: https://oj.vnoi.info/problem/bedao_m26_b
lesson: bit-manipulation
by: topalgo
---

**Idea.** Fix the right end $r$. As the left end moves left, the OR only grows, and it changes only when a new bit appears, so there are at most $20$ different values. Keep `lastBit[b]`, the last position where bit $b$ was seen. Sort these positions from the nearest to the farthest and add the bits in that order: each group of equal positions gives one new OR value. Put all values in a `set`; its size is the answer.

**Complexity.** $O(n \cdot 20 \log n)$ time.

*Explained from TopAlgo's code, shown below.*
