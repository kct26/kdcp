---
name: Advertisement
url: https://cses.fi/problemset/task/1142
lesson: stack
by: topalgo
---

**Idea.** The best rectangle has the height of some board $a_i$, and stretches as far as the boards stay at least that tall. With a monotonic stack, find for each $i$ the nearest strictly lower board on the left and on the right; the rectangle of height $a_i$ fits strictly between them, giving area $a_i \cdot (R_i - L_i - 1)$. Take the largest, in `long long`.

**Complexity.** $O(n)$ time.

*Explained from TopAlgo's code, shown below.*
