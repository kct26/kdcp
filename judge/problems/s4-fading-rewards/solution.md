**Idea.** Each machine's payouts never increase, so the best plan takes the $k$ largest payouts among all machines. Keep every machine in a max-heap keyed by its next payout. Pop the best machine $k$ times, add its payout, and push it back with its following payout $\max(0, b - j \cdot d)$ after $j$ uses.

TopAlgo's reference code for this problem is in Python and starts with a general template; the solution itself is the function `h10`.

**Complexity.** $O((n + k) \log n)$ time per test.

*Explained from TopAlgo's code, shown below.*
