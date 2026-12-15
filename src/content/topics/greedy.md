---
title: Greedy
summary: Make the choice that looks best right now, and prove it never hurts.
---

A **greedy** algorithm builds the answer step by step and always takes the option that looks best at the moment, without going back. It is usually short and fast, often just a sort and a loop. The hard part is being sure it is correct, so always try to break it with a small example, and prove it with an exchange argument.

## How it works

The usual proof is the **exchange argument**: take any optimal answer that differs from the greedy one at the first step. Show that swapping that step for the greedy choice does not make the answer worse. Repeating the swap turns the optimal answer into the greedy one, so the greedy answer is optimal too.

A greedy idea can also be wrong. With coins $\{1, 3, 4\}$ and amount $6$, "always take the biggest coin" gives $4 + 1 + 1$ (three coins), but $3 + 3$ uses two. Test small cases before trusting it.

## Steps

### Sort, then decide one by one
Most greedy solutions sort the items by a key (end time, deadline, ratio), then go through them once and take or skip each. **Complexity:** $O(n \log n)$.

```cpp
// pick as many numbers as possible with total at most 10: take the smallest first
vector<int> a = {7, 2, 5, 1, 4};
sort(a.begin(), a.end());   // 1 2 4 5 7
int total = 0, count = 0;
for (int x : a)
    if (total + x <= 10) total += x, count++;
cout << count << '\n';   // 3: 1 + 2 + 4
```

### Check with brute force
Compare the greedy answer with trying every option on many small random tests. If they ever differ, the greedy idea is wrong. **Complexity:** only for testing.

```cpp
// coins {1, 3, 4}: greedy biggest-first vs. the true minimum, for amount 6
int amount = 6, greedy = 0;
for (int c : {4, 3, 1})
    while (amount >= c) amount -= c, greedy++;
vector<int> best(7, 100);
best[0] = 0;
for (int s = 1; s <= 6; s++)
    for (int c : {1, 3, 4})
        if (c <= s) best[s] = min(best[s], best[s - c] + 1);
cout << greedy << ' ' << best[6] << '\n';   // 3 2: greedy is wrong here
```

## Example: Movie Festival
**Problem.** There are $n$ movies; movie $i$ runs from $a_i$ to $b_i$. What is the largest number of movies you can watch completely, if you can watch only one at a time?

**Idea.** Always choose the movie that **ends first** among those that start after the last chosen one ends. Exchange argument: an optimal plan's first movie ends no earlier than the greedy's first movie, so replacing it with the greedy one leaves at least as much time for the rest. Sort by end time and scan once: $O(n \log n)$.

```array
movie: A B C D E
start: 3 2 6 5 8
end: 5 4 8 9 10
hl 1 2 4
cap Sorted by end, the greedy takes $B$ (ends at $4$), then $C$ (starts at $6 \ge 4$), then $E$: $3$ movies.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> m(n);   // (end, start)
    for (auto& [e, s] : m) cin >> s >> e;
    sort(m.begin(), m.end());
    int count = 0, lastEnd = 0;
    for (auto [e, s] : m)
        if (s >= lastEnd) {
            count++;
            lastEnd = e;
        }
    cout << count << '\n';
}
```

## Example: Tasks and Deadlines
**Problem.** There are $n$ tasks; task $i$ takes $a_i$ time and has deadline $d_i$. You do them one after another from time $0$. Finishing task $i$ at time $f$ earns $d_i - f$ (which can be negative). Find the largest total reward.

**Idea.** The total is $\sum d_i - \sum f_i$. The first sum does not depend on the order, so we only need the smallest sum of finishing times. Shorter tasks should go first: if a longer task comes right before a shorter one, swapping them makes the shorter one finish earlier by more than the longer one finishes later. So sort by $a_i$. Use `long long`.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<long long, long long>> t(n);   // (duration, deadline)
    for (auto& [a, d] : t) cin >> a >> d;
    sort(t.begin(), t.end());
    long long time = 0, reward = 0;
    for (auto [a, d] : t) {
        time += a;
        reward += d - time;
    }
    cout << reward << '\n';
}
```

## Common mistakes
- Trusting a greedy idea without trying to break it: test against brute force on small inputs.
- Sorting by the wrong key (for example by start time instead of end time in Movie Festival).
- Comparators that are not a strict order, such as using `<=`.
- Overflow in running totals; use `long long`.

## Problems
- [Movie Festival](https://cses.fi/problemset/task/1629) Easy
- [Missing Coin Sum](https://cses.fi/problemset/task/2183) Medium
- [Woodcutters](https://codeforces.com/problemset/problem/545/C) Medium
- [Tasks and Deadlines](https://cses.fi/problemset/task/1630) Easy
- [Reading Books](https://cses.fi/problemset/task/1631) Medium
