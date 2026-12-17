---
name: Coin Piles
url: https://cses.fi/problemset/task/1754
lesson: complexity-sorting
by: topalgo
---

**Idea.** Every move removes $3$ coins in total, so $a + b$ must be divisible by $3$, and then there are exactly $\frac{a + b}{3}$ moves. Each move takes at least one coin from each pile, so both piles must have at least that many coins. When both conditions hold, the moves can always be arranged, so the answer is `YES`.

**Complexity.** $O(1)$ per test.

*Explained from TopAlgo's code, shown below.*
