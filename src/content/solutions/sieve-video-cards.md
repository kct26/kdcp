---
name: Video Cards
url: https://codeforces.com/problemset/problem/731/F
lesson: sieve
by: topalgo
---

**Idea.** Try every card power $i$ that appears as the leading card. Every other card $v$ is reduced to the largest multiple of $i$ not above $v$, so the total power is the sum over multiples $j$ of $i$ of $j$ times the number of cards with values in $[j, j + i - 1]$. Count the cards per value and take prefix sums, so each such range count is $O(1)$. Take the best total.

**Complexity.** $O(V \log V)$ time with $V = 2 \cdot 10^5$, because the multiples of all $i$ add up to $\frac{V}{1} + \frac{V}{2} + \cdots$.

*Explained from TopAlgo's code, shown below.*
