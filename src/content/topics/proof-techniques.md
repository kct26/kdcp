---
title: Proof Techniques
summary: Invariants, the extremal principle and pigeonhole: the reasoning behind constructive problems.
---

Many Codeforces Div. 2 B to D problems need almost no algorithm, only an observation, and the observation comes from a few standard ways of reasoning. Learn to recognise them, and always test your guess on small cases with brute force before you trust it.

## How it works

Most of these problems describe a process ("you may do this operation any number of times") or ask whether something exists. Instead of simulating, look for a quantity that the operation never changes, an element that is forced to play a special role, or a counting argument that guarantees an answer.

| Tool | The question it answers |
| --- | --- |
| Invariant | What never changes? If start and target differ in it, it is impossible. |
| Monovariant | What only goes one way? Then the process must stop. |
| Extremal principle | What about the largest, smallest or leftmost element? |
| Pigeonhole | More objects than boxes? Then two share a box. |
| Small cases | What do $n = 1, 2, 3, 4$ look like? Find the pattern, then prove it. |

## Steps

### Invariants
Find a value that every operation keeps the same: a parity, a sum modulo $k$, an XOR. If the start and the target have different values, the answer is "impossible". Example: you may add $2$ to any element; the parity of each element never changes, so $[1, 2]$ can never become $[2, 2]$.

### Monovariants
Find a value that every operation strictly increases (or decreases) and that is bounded. Then the process cannot go on forever, and the number of steps is at most the range of the value.

### Extremal principle
Look at an extreme element. The largest element, for example, cannot be the sum of two larger elements, and the leftmost position has only one neighbour. Its forced role often decides the whole answer.

### Pigeonhole
If $n + 1$ objects go into $n$ boxes, two share a box. For example, among the $n + 1$ prefix sums $p_0, p_1, \ldots, p_n$ of any $n$ numbers, two have the same remainder modulo $n$, so some subarray has a sum divisible by $n$.

```cpp
vector<int> a = {3, 1, 4, 1, 5};
int n = a.size();
map<int, int> firstSeen = {{0, 0}};   // remainder -> prefix length
int pre = 0;
for (int i = 1; i <= n; i++) {
    pre = (pre + a[i - 1]) % n;
    if (firstSeen.count(pre)) {
        cout << firstSeen[pre] + 1 << ".." << i << '\n';   // 2..3: 1 + 4 = 5
        break;
    }
    firstSeen[pre] = i;
}
```

### Small cases and brute force
Write a brute force for tiny inputs, print its answers for $n = 1, 2, \ldots, 10$, and look for the pattern. Prove the pattern only after you have seen it.

## Example: Subarray Divisibility
**Problem.** Given $n$ integers (possibly negative), count the subarrays whose sum is divisible by $n$.

**Idea.** The sum of $a_{l+1}, \ldots, a_r$ is $p_r - p_l$, divisible by $n$ exactly when $p_r$ and $p_l$ have the same remainder. So count, for each remainder, how many prefix sums have it; a remainder seen $c$ times before gives $c$ new subarrays. Keep remainders in $[0, n)$ with `((p % n) + n) % n` because of negative numbers. $O(n)$.

```array
index 0
a: . 3 1 2 7 4
p%5: 0 3 4 1 3 2
hl 1:1 1:4
cap Prefix sums $p_1 = 3$ and $p_4 = 13$ have the same remainder $3$, so $a_2 + a_3 + a_4 = 1 + 2 + 7 = 10$ is divisible by $5$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> seen(n, 0);
    seen[0] = 1;   // the empty prefix
    long long pre = 0, answer = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        pre = ((pre + x) % n + n) % n;
        answer += seen[pre];
        seen[pre]++;
    }
    cout << answer << '\n';
}
```

## Example: Two Sets
**Problem.** Split the numbers $1, 2, \ldots, n$ into two sets with equal sums, or say it is impossible.

**Idea.** Invariant first: the total is $\dfrac{n(n+1)}{2}$, so it must be even, otherwise it is impossible. If it is even, a greedy works: go from $n$ down to $1$ and put $i$ into the first set while it still fits into the target $\dfrac{n(n+1)}{4}$. Every remaining target value below $i$ can still be filled by smaller numbers, so the first set ends exactly at the target.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    long long total = n * (n + 1) / 2;
    if (total % 2 != 0) {
        cout << "NO\n";
        return 0;
    }
    long long need = total / 2;
    vector<long long> first, second;
    for (long long i = n; i >= 1; i--) {
        if (i <= need) {
            first.push_back(i);
            need -= i;
        } else second.push_back(i);
    }
    cout << "YES\n" << first.size() << '\n';
    for (long long x : first) cout << x << ' ';
    cout << '\n' << second.size() << '\n';
    for (long long x : second) cout << x << ' ';
    cout << '\n';
}
```

## Common mistakes
- Proving a pattern you only guessed from one or two cases; check at least five with brute force.
- Forgetting negative numbers when taking remainders: `-3 % 5` is `-3` in C++.
- Looking for an invariant of the whole array when one exists per element (or the other way round).
- Using `int` for $\dfrac{n(n+1)}{2}$ when $n$ is up to $10^6$.

## Problems
- [Raising Bacteria](https://codeforces.com/problemset/problem/579/A) Easy
- [Subarray Divisibility](https://cses.fi/problemset/task/1662) Medium
- [Two Sets](https://cses.fi/problemset/task/1092) Easy
- [Permutations](https://cses.fi/problemset/task/1070) Easy
- [Palindrome Reorder](https://cses.fi/problemset/task/1755) Easy
- [Gray Code](https://cses.fi/problemset/task/2205) Medium
