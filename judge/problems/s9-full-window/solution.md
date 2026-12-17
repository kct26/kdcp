**Idea.** Use two pointers with the count of each value in the window and a counter `tot` of how many values already reach their quota. When adding or removing an element, `tot` changes only when that value's count crosses its quota $b_v$. Move the right end forward; while `tot` equals $m$, the window is valid: record its length and shrink it from the left.

**Complexity.** $O(n + m)$ time per test.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
