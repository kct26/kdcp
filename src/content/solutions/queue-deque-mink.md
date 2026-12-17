---
name: MINK
url: https://oj.vnoi.info/problem/mink
lesson: queue-deque
by: topalgo
---

**Idea.** This is the sliding window minimum. Keep a deque of values that increases from front to back. When a new value arrives, pop from the back every value larger than it: they leave the window before it and are never smaller, so they can never be the minimum again. The front is the minimum of the window. When the window moves, if its leftmost value equals the front, pop the front.

**Complexity.** $O(n)$ time per test.

*Explained from TopAlgo's code, shown below.*
