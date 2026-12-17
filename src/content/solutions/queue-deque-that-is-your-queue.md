---
name: That is Your Queue
url: https://vjudge.net/problem/UVA-12207
lesson: queue-deque
by: topalgo
---

**Idea.** Only the first $\min(P, C)$ citizens can ever be served, since there are only $C$ commands, so the queue holds at most $1000$ people. For `N`, print the front person and move them to the back. For `E x`, rebuild the queue with $x$ at the front followed by everyone else in their old order.

**Complexity.** $O(C \cdot \min(P, C))$ time per case, because an `E` command rebuilds the queue.

*Explained from TopAlgo's code, shown below.*
