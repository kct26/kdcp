---
name: Colliders
url: https://codeforces.com/problemset/problem/154/B
lesson: sieve
by: topalgo
---

**Idea.** Two numbers conflict when they share a divisor greater than $1$. Precompute the divisor lists (all divisors above $1$) of every number. Keep `number[d]`, the active collider divisible by $d$, or $-1$. To turn on $x$: if it is already on, say so; otherwise look through its divisors, and if any `number[d]` is set, report that conflict; else turn it on and set `number[d] = x` for all its divisors. Turning off $x$ clears those entries again. This works because active colliders never share a divisor.

**Complexity.** $O(n \log n)$ to build the lists, then $O(\tau(x))$ per request, where $\tau(x)$ is the number of divisors of $x$.

*Explained from TopAlgo's code, shown below.*
