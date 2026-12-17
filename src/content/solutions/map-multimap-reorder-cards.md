---
name: Reorder Cards
url: https://atcoder.jp/contests/abc213/tasks/abc213_c
lesson: map-multimap
by: topalgo
---

**Idea.** Removing empty rows and columns keeps the order of the rows and of the columns, so each card's new row is the rank of its row among the distinct rows, and the same for columns. Compress the rows and the columns separately: sort the values, give each distinct value the next number, and print the numbers of each card.

**Complexity.** $O(n \log n)$ time.

*Explained from TopAlgo's code, shown below.*
