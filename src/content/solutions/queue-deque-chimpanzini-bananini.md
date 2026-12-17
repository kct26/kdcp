---
name: Chimpanzini Bananini
url: https://codeforces.com/problemset/problem/2094/G
lesson: queue-deque
by: topalgo
---

**Idea.** Never move elements around. Keep a deque, a flag saying whether it is reversed, the sum of the values $S$, and the answer $R = \sum i \cdot a_i$. Appending $k$ at the end adds $(\mathit{size} + 1) \cdot k$. Reversing turns position $i$ into $\mathit{size} + 1 - i$, so the new answer is $(\mathit{size} + 1) \cdot S - R$, and only the flag changes. A cyclic shift moves the last element $x$ to the front: every other element moves one place right, so $R$ grows by $S - x$, while $x$ goes from position $\mathit{size}$ to $1$. The flag decides which end of the deque is the logical end.

**Complexity.** $O(1)$ per operation.

*Explained from TopAlgo's code, shown below.*
