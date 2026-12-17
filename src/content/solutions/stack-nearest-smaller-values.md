---
name: Nearest Smaller Values
url: https://cses.fi/problemset/task/1645
lesson: stack
by: topalgo
---

**Idea.** Keep a stack of positions whose values increase from bottom to top, with a wall at position $0$. For each new $a_i$, pop every position whose value is at least $a_i$: such a position can never be the answer for $a_i$ or anything after it, because $a_i$ is closer and not larger. The top is then the nearest smaller value to the left (or $0$). Push $i$.

**Complexity.** $O(n)$ time: each position is pushed and popped once.

*Explained from TopAlgo's code, shown below.*
