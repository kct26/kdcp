**Idea.** Fill the days from the last one backwards. On day $d$, every task with deadline at least $d$ may be done that day, so add the tasks with deadline exactly $d$ to a max-heap of available payoffs, then spend day $d$ on the best task in the heap. Going backwards means a task with a late deadline is never wasted on a day that an early-deadline task needs.

**Complexity.** $O(n \log n)$ time per test.

**Another way.** Process the tasks by increasing deadline and keep the chosen payoffs in a min-heap. If the heap holds more tasks than the current deadline allows, drop the cheapest.

*Explained from TopAlgo's code, shown below.*
