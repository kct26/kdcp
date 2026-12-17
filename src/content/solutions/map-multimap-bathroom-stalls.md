---
name: Bathroom Stalls
url: https://dmoj.ca/problem/gcj17qrc
lesson: map-multimap
by: topalgo
---

**Idea.** A person always picks the middle of the largest empty stretch, and a stretch of length $L$ splits into $\lfloor \frac{L-1}{2} \rfloor$ and $L - 1 - \lfloor \frac{L-1}{2} \rfloor$. Only a few different lengths ever appear (at most two per level of halving), so handle all stretches of the same length together. Keep a max-heap of lengths and a `map` with how many stretches have each length. Take the largest length: if its count is at least the number of people left, the last person uses one of these and the answer is the two parts; otherwise all of them are used, add their parts to the map, and subtract the count.

**Complexity.** $O(\log^2 n)$ per test.

*Explained from TopAlgo's code, shown below.*
