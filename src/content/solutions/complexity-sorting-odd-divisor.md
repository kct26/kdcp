---
name: Odd Divisor
url: https://codeforces.com/problemset/problem/1475/A
lesson: complexity-sorting
by: topalgo
---

**Idea.** Divide $n$ by $2$ as long as it is even. What is left is the odd part of $n$. If it is $1$, then $n$ is a power of two and has no odd divisor greater than $1$ (`NO`); otherwise that odd part is such a divisor (`YES`). Use `long long`, since $n$ goes up to $10^{14}$.

**Complexity.** $O(\log n)$ per test.

*Explained from TopAlgo's code, shown below.*
