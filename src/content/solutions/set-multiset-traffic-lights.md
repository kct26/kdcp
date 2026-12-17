---
name: Traffic Lights
url: https://cses.fi/problemset/task/1163
lesson: set-multiset
by: topalgo
---

**Idea.** Keep the stretches between lights in a `set` of pairs (start, length), and all lengths in a max-heap with a second heap of lengths that were removed (lazy deletion). A new light at $p$ falls inside exactly one stretch, found with `upper_bound`: remove it and add the two parts. After popping matching tops from both heaps, the top of the first heap is the longest passage.

**Complexity.** $O(n \log n)$ time.

*Explained from TopAlgo's code, shown below.*
