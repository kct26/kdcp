---
name: Powering the Hero (Hard Version)
url: https://codeforces.com/problemset/problem/1800/C2
lesson: heap
by: topalgo
---

**Idea.** Each hero card can take any bonus card that came before it and has not been used yet, and the order of use does not matter. So keep the unused bonus cards in a max-heap; when a hero appears, give it the largest bonus in the heap, if any.

**Complexity.** $O(n \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
