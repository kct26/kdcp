---
name: STPAR - Street Parade
url: https://www.spoj.com/problems/STPAR/
lesson: two-pointers
by: topalgo
---

**Idea.** The side street works like a stack. Let `currentTruck` be the next number that must go on. For each arriving truck, first let out of the side street every truck on top that is the one we need; then if the arriving truck is the one we need, it goes straight through, otherwise it waits on top of the side street. At the end, empty the side street the same way. The order is possible when every truck went out, that is when `currentTruck` passed $n$.

**Complexity.** $O(n)$ time per case.

*Explained from TopAlgo's code, shown below.*
