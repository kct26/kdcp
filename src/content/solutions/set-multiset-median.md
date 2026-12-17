---
name: Median
url: https://oj.vnoi.info/problem/icpc22_mb_h
lesson: set-multiset
by: topalgo
---

**Idea.** Keep the values in two `multiset`s: `smaller` with the lower half and `larger` with the upper half, where `smaller` has the same number of values as `larger` or one more. A new value goes into `smaller` if it is at most its largest value, otherwise into `larger`; a removed value is erased from whichever set holds it. After each change, move border values across until the sizes are right again. The median is the largest value of `smaller` when the count is odd, or the average of the two border values when it is even.

**Complexity.** $O(q \log q)$ time.

*Explained from TopAlgo's code, shown below.*
