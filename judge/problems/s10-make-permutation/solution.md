**Idea.** First, every value that is already between $1$ and $n$ stays as it is, since it is already part of the permutation; if a value appears several times, only one copy stays. The other numbers must fill the missing values, and $V$ is the largest of them.

Try every $k$. A number $x$ becomes $p$ after $y$ divisions exactly when $x = p \cdot k^y$. So go through the powers $k^y \le V$ from small to large, and for every missing value $p$ check whether some leftover number equals $p \cdot k^y$, using a count array `cnt`. If so, use it: $p$ is filled at a cost of $y$ operations. If every missing value gets filled, this $k$ is a candidate. Afterwards undo the changes before trying the next $k$.

**Complexity.** About $O(n + V \log V)$ time per test: over all $k$ and $y$ the number of checked products is $O(V \log V)$, and each change or undo is $O(1)$ (the `set` of missing values adds a $\log$ factor).

*Idea from TopAlgo's written solution. The code below is TopAlgo's.*
