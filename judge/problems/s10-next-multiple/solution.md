**Idea.** Let $V = \max(a)$. Walk over the multiples of every number to build the list of divisors of each value up to $V$. Then go through the list from right to left, keeping `nearest[d]`, the closest position already passed whose value is divisible by $d$. At position $i$, the answer is `nearest[a[i]]`, read before the update; then position $i$ becomes the closest one for every divisor $d$ of $a_i$, so set `nearest[d] = i` for each of them.

**Complexity.** $O(V \log V + n + D)$ time per test, where $D$ is the total number of divisors of all the $a_i$.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
