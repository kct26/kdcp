---
name: Counting Divisors
url: https://cses.fi/problemset/task/1713
lesson: sieve
by: topalgo
---

**Idea.** Fill a table for every number at once: each $i$ is a divisor of $i, 2i, 3i, \ldots$, so add $1$ to each of those. Then answer every query from the table.

**Complexity.** $\frac{L}{1} + \frac{L}{2} + \cdots + \frac{L}{L} \approx L \ln L$ steps with $L = 10^6$, then $O(1)$ per query.

*Explained from TopAlgo's code, shown below.*
