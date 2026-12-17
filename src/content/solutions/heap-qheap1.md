---
name: QHEAP1
url: https://www.hackerrank.com/challenges/qheap1/problem
lesson: heap
by: topalgo
---

**Idea.** A `priority_queue` cannot delete an arbitrary value, so delete lazily. Keep one min-heap of inserted values and a second min-heap of deleted values. To print the minimum, first pop from both heaps while their tops are equal (that minimum was deleted), then print the top of the first heap.

**Complexity.** $O(q \log q)$ time.

*Explained from TopAlgo's code, shown below.*
