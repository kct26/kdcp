---
name: Add All
url: https://vjudge.net/problem/UVA-10954
lesson: heap
by: topalgo
---

**Idea.** Always add the two smallest numbers: every number is paid for each time it is part of an addition, so the small ones should take part in the most additions, like building a Huffman tree. Keep the numbers in a min-heap, pop the two smallest, add their sum to the cost, and push the sum back, until one number is left.

**Complexity.** $O(n \log n)$ time per case.

*Explained from TopAlgo's code, shown below.*
