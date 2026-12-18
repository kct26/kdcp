**Idea.** Sort the segments by their right end $r$, and keep a set of the numbers that are still free, starting with $1, 2, \ldots, n$. Go through the segments in that order. Each segment takes the smallest free number that is at least its $l$, found with `lower_bound` on the set, and that number is erased. If there is no such number, or it is bigger than $r$, this segment has nothing left to pick, so print `NO`. If every segment gets a number, print `YES`.

**Why this works.** The segment that ends first has the fewest choices later, so it should pick before the others. Among its choices it takes the smallest one, which keeps the larger numbers for segments that end later. If some valid choice gives this segment a different number $y$, swapping $y$ with our smaller pick still leaves a valid choice, so the greedy never loses an answer that exists.

**Complexity.** $O(n \log n)$ time per test: sorting, plus one `lower_bound` and one erase on the set for each segment.

**Another way.** Go through the numbers $1, 2, \ldots, n$ instead, keeping the right ends of the segments that have started in a min-heap. Each number goes to the started segment that ends soonest. This is also $O(n \log n)$.
