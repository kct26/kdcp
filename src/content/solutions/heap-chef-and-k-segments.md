---
name: Chef and K Segments
url: https://www.codechef.com/problems/CHEFKO
lesson: heap
by: topalgo
---

**Idea.** Sort the segments by their left end. The intersection of the chosen segments runs from the largest left end to the smallest right end. Try every segment as the one with the largest left end: it must be chosen, and the other $k - 1$ should be the earlier segments with the largest right ends. Keep a min-heap of right ends: for each new segment, drop the smallest right end in the heap and push the new one. The candidate answer is the heap's smallest right end minus the current left end, when that is not negative.

**Complexity.** $O(n \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
