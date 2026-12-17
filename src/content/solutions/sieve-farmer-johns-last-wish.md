---
name: Farmer John's Last Wish
url: https://codeforces.com/problemset/problem/2148/G
lesson: sieve
by: topalgo
---

**Idea.** Take a prefix and let $g$ be its gcd. To make the gcd drop as late as possible, put first as many elements as possible that share a common divisor $d$ larger than $g$, then one element that is not divisible by $d$ (one exists, because the gcd of everything is only $g$). So the answer is the largest number of elements divisible by one $d > g$. Any such $d$ is a multiple of $g$, and $g \cdot p$ for a prime $p$ dividing $d / g$ is divisible by at least as many elements, so only $d = g \cdot p$ needs checking.

Keep `cnt[d]`, how many elements of the prefix are divisible by $d$, updated through the divisor list of each new element, and a `multiset` holding `cnt[g * p]` for every prime $p$ with $g \cdot p \le n$; the answer is its largest value. When a new element at position $i$ makes the gcd drop, the $i - 1$ earlier elements all share the old, larger gcd, so the answer is $i - 1$, and the multiset is rebuilt for the new $g$. The gcd can drop only $O(\log n)$ times.

**Complexity.** $O(n \log n)$ for the divisor lists and primes, plus $O(D \log n)$ for the updates, where $D$ is the total number of divisors of the elements.

*Explained from TopAlgo's code, shown below.*
