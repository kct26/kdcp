**Idea.** Let $V = \max(a)$. Build `pos[d]`, the positions whose values are divisible by $d$, using the divisor lists of the values. For each $d$ the problem becomes: on the list `pos[d]`, for every position find the nearest later position with a larger value. That is the classic next greater element, solved with a stack in one pass from the right; add $j - i$ for every position that has one.

**Complexity.** $O(V \log V + n + D)$ time per test, where $D$ is the total number of divisors of all the $a_i$.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
