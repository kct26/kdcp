**Idea.** Sort the segments by their left end. Go through the numbers $c = 1, 2, \ldots, n$ and give each one to a segment. At $c$, add the right ends of the segments that have started into a min-heap. The segment that ends soonest should take $c$, because the others can still wait. If the heap's smallest right end is already below $c$, that segment can never get a number, so the answer is `NO`; if the heap is empty, nobody can take $c$, and since there are exactly $n$ segments for $n$ numbers the answer is also `NO`. If every number finds a segment, the answer is `YES`.

**Complexity.** $O(n \log n)$ time per test.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
