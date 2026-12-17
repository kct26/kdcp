---
name: Missing Number
url: https://cses.fi/problemset/task/1083
lesson: complexity-sorting
by: topalgo
---

**Idea.** The numbers $1$ to $n$ add up to $\frac{n(n+1)}{2}$. Subtract every given number; what remains is the missing one. Use `long long` for the sum.

**Complexity.** $O(n)$ time.

*Explained from TopAlgo's code, shown below.*
