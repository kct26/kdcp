**Idea.** Use the operation number as the creation time. Keep `events[c]`, a `deque` of the creation times of the elements with label $c$ (in a `map`), and `id`, a `map` from creation time to label for the elements that still exist. Creating an element appends its time to `events[c]` and adds it to `id`. Removing the oldest element of label $c$ takes the front of `events[c]` and erases that time from `id`. The oldest element overall is the smallest key in `id`.

**Complexity.** $O(q \log q)$ time per test.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
