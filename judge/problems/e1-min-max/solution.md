**Idea.** Start both the minimum and the maximum from the first element (not from $0$), then update them with every other element.

**Complexity.** $O(n)$ time per test.

**Notes.** Starting from $0$ breaks when every value is negative (the maximum stays $0$) or every value is positive (the minimum stays $0$).

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
