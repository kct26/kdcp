**Idea.** Simulate exactly what the statement says, keeping each job as a pair (value, label) in two queues $A$ and $B$. Take from $A$ if it is not empty, otherwise from $B$. A value of $1$ prints its label; an even value goes to $B$ halved; an odd value goes back to $A$ minus one.

**Complexity.** $O(n \log V)$ time per test, where $V$ is the largest value: a value is halved at least every second step, so each job takes at most about $2 \log_2 V$ steps.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
