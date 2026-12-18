**Idea.** Every element smaller than a later element to its right is removed sooner or later, so compute the round in which each one goes. Scan from left to right with a stack of pairs (value, rounds), where rounds is how many rounds it takes before everything smaller just to the left of that value is gone. When $a_i$ arrives, all stack values smaller than $a_i$ will be removed. The closest one goes in round $1$, and each further one goes at least one round after the previous one, but never before its own left side has cleared: so `cnt = max(cnt + 1, rounds of the popped element)`. Push $a_i$ with that count. The answer is the largest count.

**Complexity.** $O(n)$ time per test: each element is pushed and popped at most once.

**Notes.** Simulating round by round is too slow when the answer is large.

**Another way.** The same rounds can be computed scanning from right to left with a monotonic stack.

*Explained from TopAlgo's code, shown below.*
