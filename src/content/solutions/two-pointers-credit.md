---
name: Credit
url: https://oj.vnoi.info/problem/olp_kc24_credit
lesson: two-pointers
by: topalgo
---

**Idea.** Sort the pairs by $a$. Then it is best to choose a block of consecutive pairs: going through the chosen values in sorted order makes each step a difference of neighbours, and filling the gaps of the block only adds $b$ and never makes the largest step bigger. So the task is: find a window with total $b$ at least $C$ that has the smallest largest gap between neighbours. Use two pointers on the window and a deque that keeps the maximum of the gaps inside it (the sliding window maximum). While the total is at least $C$, record the maximum gap and shrink from the left.

**Complexity.** $O(n \log n)$ time, for the sort.

*Explained from TopAlgo's code, shown below.*
