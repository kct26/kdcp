---
name: Take a Guess
url: https://codeforces.com/problemset/problem/1556/D
lesson: bit-manipulation
by: topalgo
---

**Idea.** For any two numbers, $x + y = (x \mathbin{\&} y) + (x \mathbin{|} y)$. Ask AND and OR for the pairs $(1, 2)$, $(2, 3)$ and $(3, 1)$ to get the three pair sums, and solve for $a_1$, $a_2$, $a_3$ (half the total of the sums, minus the opposite pair). For every other $i$, ask AND and OR of $(1, i)$, and $a_i = (\mathit{and} + \mathit{or}) - a_1$. That is $2n$ questions. Sort the values and report the $k$-th.

**Complexity.** $2n$ questions, and $O(n \log n)$ time.

*Explained from TopAlgo's code, shown below.*
