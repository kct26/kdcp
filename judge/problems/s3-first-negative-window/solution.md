**Idea.** Keep a queue with the positions of the negative numbers inside the current window, in order. The answer for the window is the value at the front of the queue, or $0$ if it is empty. Before the window slides one step to the right, its left end leaves: if the front of the queue is that position, pop it. Then push the new right end if it is negative.

TopAlgo's code is shown with one fix: it now checks that the queue is not empty before reading its front. Reading `front()` of an empty queue is undefined behaviour in C++ and gave wrong answers on some of this site's tests.

**Complexity.** $O(n)$ time per test: each position enters and leaves the queue once.

*Explained from TopAlgo's code, shown below.*
