---
name: Books
url: https://codeforces.com/problemset/problem/279/B
lesson: two-pointers
by: topalgo
---

**Idea.** Use two pointers. Move the right end forward and add the reading time of its book; while the total is more than $t$, drop the book at the left end. The window is now the longest one ending here that fits, so update the answer with its length.

**Complexity.** $O(n)$ time.

*Explained from TopAlgo's code, shown below.*
