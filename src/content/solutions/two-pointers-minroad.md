---
name: Con đường Tùng Trúc (MINROAD)
url: https://oj.vnoi.info/problem/minroad
lesson: two-pointers
by: topalgo
---

**Idea.** Sort the trees by position. Use two pointers with the counts of the two kinds of trees in the window. Move the right end forward; while the window has at least $a$ of the first kind and $b$ of the second, record its length (last position minus first position) and drop the tree at the left end. If no window ever qualifies, print $-1$.

**Complexity.** $O(n \log n)$ time, for the sort.

*Explained from TopAlgo's code, shown below.*
