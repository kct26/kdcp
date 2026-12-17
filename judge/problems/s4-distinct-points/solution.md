**Idea.** Assign the seats from the highest one downwards. At seat $s$, every guest with $r_i \ge s$ is allowed to sit there, so add those guests' values to a max-heap, then give seat $s$ to the most valuable waiting guest. When the heap is empty, the seats between here and the next guest's $r_i$ would stay empty anyway, so TopAlgo jumps straight to that seat.

**Complexity.** $O(n \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
