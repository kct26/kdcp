**Idea.** Each value should become its rank among the distinct values. Sort a copy of the list, and walk through it giving the next number $1, 2, 3, \ldots$ to every value not seen before, stored in a `map`. Then print the number of each original value.

**Complexity.** $O(n \log n)$ time per test.

**Another way.** Sort, remove duplicates, then find each value's position with `lower_bound`.

*Explained from TopAlgo's code, shown below.*
