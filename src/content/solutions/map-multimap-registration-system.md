---
name: Registration System
url: https://codeforces.com/problemset/problem/4/C
lesson: map-multimap
by: topalgo
---

**Idea.** Keep a `map` from each name to how many times it has been requested. A new name gets `OK`. A repeated name gets the name followed by its current count, and the count goes up by one.

**Complexity.** $O(n \log n)$ string comparisons.

*Explained from TopAlgo's code, shown below.*
