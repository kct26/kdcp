---
name: Maximal AND
url: https://codeforces.com/problemset/problem/1669/H
lesson: bit-manipulation
by: topalgo
---

**Idea.** Build the answer from the highest bit down, because one high bit is worth more than all the lower bits together. For bit $b$, count the elements that do not have it yet; if at most $k$ operations remain for them, turn the bit on in all of them, add $2^b$ to the answer and spend those operations. Otherwise skip the bit.

**Complexity.** $O(31 \cdot n)$ time per test.

*Explained from TopAlgo's code, shown below.*
