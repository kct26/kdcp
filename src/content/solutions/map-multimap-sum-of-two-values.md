---
name: Sum of Two Values
url: https://cses.fi/problemset/task/1640
lesson: map-multimap
by: topalgo
---

**Idea.** Go through the array keeping a `map` from each value seen so far to its position. For $a_i$, if $x - a_i$ is already in the map, the two positions are an answer. Otherwise store $a_i$. Checking before storing makes sure the two positions are different.

**Complexity.** $O(n \log n)$ time.

*Explained from TopAlgo's code, shown below.*
