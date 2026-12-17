---
name: Rock and Lever
url: https://codeforces.com/problemset/problem/1420/B
lesson: bit-manipulation
by: topalgo
---

**Idea.** For two numbers, $a_i \mathbin{\&} a_j \ge a_i \oplus a_j$ holds exactly when they have the same highest set bit: then that bit is in the AND and not in the XOR, and otherwise the XOR has a higher bit than the AND. So group the numbers by their highest bit and add $\frac{c(c-1)}{2}$ for each group of size $c$. TopAlgo walks the bits from high to low and marks each number in the group of the first bit it has.

**Complexity.** $O(30 \cdot n)$ time per test.

*Explained from TopAlgo's code, shown below.*
