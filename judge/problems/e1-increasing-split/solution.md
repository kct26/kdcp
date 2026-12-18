**Idea.** Keep a `multiset` with the last element of every subsequence started so far. For a new value $a_i$, find the largest last element that is still smaller than $a_i$. If it exists, $a_i$ extends that subsequence: erase the old last element. Then insert $a_i$ as a last element. Taking the largest smaller value keeps the smaller ends free for smaller values later. The answer is the size of the multiset.

**Complexity.** $O(n \log n)$ time per test.

**Notes.** Find the largest last element below $a_i$ with `lower_bound(a_i)` and one step back. Equal ends can occur, which is why it must be a `multiset`, not a `set`.

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
