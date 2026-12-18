**Idea.** Read the numbers one at a time and keep every even value in a `vector`, in the order they arrive. TopAlgo tests `abs(x) % 2 == 0`: in C++ the remainder of a negative odd number is $-1$, so testing for $0$ (not for $1$) is what works for negative numbers too. If the vector is empty at the end, print `-1`; otherwise print it.

**Complexity.** $O(n)$ time per test.

**Notes.** $0$ is even too. Testing for odd with `x % 2 == 1` misses negative odd numbers, so test for even with `x % 2 == 0`.

*Explained from TopAlgo's code, shown below.*
