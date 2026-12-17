---
name: FPRIME
url: https://oj.vnoi.info/problem/fc075_fprime
lesson: sieve
by: topalgo
---

**Idea.** Testing each number up to $\sqrt{N}$ is about $3 \cdot 10^9$ steps for $10^6$ queries. Instead run the sieve of Eratosthenes once up to $10^7$: mark every number prime, then for each $i$ still marked prime, unmark its multiples $2i, 3i, \ldots$. Each query is then one lookup in `isPrime`.

**Complexity.** $O(L \log \log L)$ for the sieve with $L = 10^7$ (the class bound $L \ln L$ also holds), then $O(1)$ per query.

*Explained from TopAlgo's code, shown below.*
