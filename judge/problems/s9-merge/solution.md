**Idea.** Both lists are sorted, so the smallest element not yet taken is always at the front of what is left of one of them. Keep a pointer into each list. While both have elements, compare the two front elements, write the smaller one (the one from $a$ on a tie) and move that pointer. When one list runs out, copy the rest of the other.

This is the merge step of merge sort, which comes later in the course.

**Complexity.** $O(n + m)$ time per test: each element is written once.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
