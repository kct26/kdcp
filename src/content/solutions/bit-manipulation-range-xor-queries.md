---
name: Range Xor Queries
url: https://cses.fi/problemset/task/1650
lesson: bit-manipulation
by: topalgo
---

**Idea.** XOR works like a sum and is its own inverse. With prefix XORs $p_i = a_1 \oplus \cdots \oplus a_i$, the XOR of $[l, r]$ is $p_r \oplus p_{l-1}$.

**Complexity.** $O(n + q)$ time.

*Explained from TopAlgo's code, shown below.*
