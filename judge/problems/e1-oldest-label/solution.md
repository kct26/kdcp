**Idea.** Use the operation number as the creation time. Keep `events[c]`, a `deque` of the creation times of the elements with label $c$ (in a `map`), and `id`, a `map` from creation time to label for the elements that still exist. Creating an element appends its time to `events[c]` and adds it to `id`. Removing the oldest element of label $c$ takes the front of `events[c]` and erases that time from `id`. The oldest element overall is the smallest key in `id`.

**Complexity.** $O(q \log q)$ time per test.

**Another way.** Keep one queue of creation times per label (a `map` from label to `queue`), so `2 c` removes the front of the queue of $c$. Also keep one queue of all elements in creation order, and mark removed elements in an array by creation time. For `3`, pop removed elements off the front of the big queue until its front still exists. Each element leaves the big queue once, so this is also fast.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
