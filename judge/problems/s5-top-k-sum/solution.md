**Idea.** Split the scores into two multisets: `large` with the $k$ largest and `small` with the rest, and keep the sum of `large`. After every change, rebalance: move the largest of `small` up while `large` has fewer than $k$ scores, move the smallest of `large` down while it has more, then swap the two border elements while the largest of `small` is bigger than the smallest of `large`. A change of $x$ to $y$ removes $x$ from whichever multiset holds it and inserts $y$ into `small`; the rebalance puts it in the right place.

**Complexity.** $O((n + q) \log n)$ time per test: each operation moves only a few elements.

*Explained from TopAlgo's code, shown below.*
