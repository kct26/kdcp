**Idea.** Keep a min-heap with the $k$ largest values seen so far. Push each new value; if the heap now holds more than $k$ values, pop the smallest. Once the heap has $k$ values, its top is the $k$-th largest.

**Complexity.** $O(n \log k)$ time per test.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
