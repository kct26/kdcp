---
title: Two Pointers
summary: Move two indices that only go forward, turning O(n²) scans into O(n).
---

Many problems ask about pairs of positions or about segments $[l, r]$ of an array. Trying every pair costs $O(n^2)$. If one index only ever moves forward when the other does, both together move at most $2n$ times, so the scan costs $O(n)$. These two indices are the **two pointers**.

## How it works

There are two common shapes.

**Sliding window.** Both pointers move to the right. For each right end $r$, move the left end $l$ forward until the window $[l, r]$ is valid again. This works when shrinking a valid window keeps it valid (for example, positive numbers with sum $\le t$).

```array
index 0
a: 2 1 3 4 1 2
range 1 3 sum 8
ptr 1 l
ptr 3 r
cap Longest window with sum $\le 8$: when $r$ moves on, $l$ moves on until the sum fits again. Neither pointer ever goes back.
```

**Opposite ends.** On a **sorted** array, start with $l$ at the left and $r$ at the right. If $a_l + a_r$ is too small, only a larger $a_l$ can help, so move $l$ right; if it is too big, move $r$ left.

```array
index 0
a: 1 2 4 7 11 15
hl 2 4
ptr 0 l
ptr 5 r
cap Target $15$: $1 + 15$ is too big, so $r$ moves left; $1 + 11$ is too small, so $l$ moves right... until $4 + 11 = 15$.
```

## Steps

### Sliding window
For each `r` from left to right: add `a[r]` to the window, then while the window is not valid remove `a[l]` and increase `l`. Now `[l, r]` is the longest valid window ending at `r`. **Complexity:** $O(n)$, because `l` and `r` each move at most $n$ times.

```cpp
vector<int> a = {2, 1, 3, 4, 1, 2};
long long t = 8, sum = 0;
int best = 0;
for (int l = 0, r = 0; r < (int)a.size(); r++) {
    sum += a[r];
    while (sum > t) sum -= a[l++];
    best = max(best, r - l + 1);
}
cout << best << '\n';   // 3: for example 1 3 4
```

### Opposite ends
Sort first. While `l < r`: compare `a[l] + a[r]` with the target and move the pointer that can fix the difference. **Complexity:** $O(n)$ after an $O(n \log n)$ sort.

```cpp
vector<int> a = {1, 2, 4, 7, 11, 15};   // sorted
int target = 15, l = 0, r = (int)a.size() - 1;
while (l < r) {
    int s = a[l] + a[r];
    if (s == target) break;
    if (s < target) l++;
    else r--;
}
cout << a[l] << " + " << a[r] << '\n';   // 4 + 11
```

### Two arrays
Walk through two sorted arrays at the same time, always moving the pointer at the smaller value. This merges them, or counts common elements, in $O(n + m)$.

```cpp
vector<int> a = {1, 3, 5, 8}, b = {2, 3, 8, 9};
int i = 0, j = 0, common = 0;
while (i < (int)a.size() && j < (int)b.size()) {
    if (a[i] == b[j]) common++, i++, j++;
    else if (a[i] < b[j]) i++;
    else j++;
}
cout << common << '\n';   // 2: the values 3 and 8
```

## Example: Books
**Problem.** Valera has $t$ minutes and $n$ books in a row; book $i$ takes $a_i$ minutes. He starts at any book and reads books one after another, finishing each. How many books can he read?

**Idea.** He reads a segment $[l, r]$ with sum $\le t$, and we want the longest one. All $a_i$ are positive, so a shorter segment inside a good one is also good: the sliding window works. For each $r$, move $l$ right while the sum is over $t$, then compare $r - l + 1$ with the best.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long t;
    cin >> n >> t;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long sum = 0;
    int best = 0;
    for (int l = 0, r = 0; r < n; r++) {
        sum += a[r];
        while (sum > t) sum -= a[l++];
        best = max(best, r - l + 1);
    }
    cout << best << '\n';
}
```

## Example: Sum of Two Values
**Problem.** Given $n$ numbers and a target $x$, print two positions whose values add up to $x$, or `IMPOSSIBLE`.

**Idea.** Sort the values but keep their original positions as pairs `(value, position)`. Then use opposite ends: if the sum is too small move $l$ right, if too big move $r$ left. Why is nothing missed? When $a_l + a_r < x$, the value $a_l$ cannot pair with anything left of $r$ either (those are even smaller), so $a_l$ can be dropped. The other case is the mirror image.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long x;
    cin >> n >> x;
    vector<pair<long long, int>> a(n);   // (value, original position)
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i + 1;
    }
    sort(a.begin(), a.end());
    int l = 0, r = n - 1;
    while (l < r) {
        long long s = a[l].first + a[r].first;
        if (s == x) {
            cout << a[l].second << ' ' << a[r].second << '\n';
            return 0;
        }
        if (s < x) l++;
        else r--;
    }
    cout << "IMPOSSIBLE\n";
}
```

## Common mistakes
- Using a sliding window when values can be negative: shrinking a window can then make the sum bigger, so the window is no longer monotonic.
- Forgetting to sort before the opposite-ends method.
- Losing the original positions after sorting; store `(value, position)` pairs.
- Moving `l` past `r`: an empty window must be handled (sum $0$, length $0$).

## Problems
- [Books](https://codeforces.com/problemset/problem/279/B) Easy
- [STPAR - Street Parade](https://www.spoj.com/problems/STPAR/) Easy
- [Credit](https://oj.vnoi.info/problem/olp_kc24_credit) Medium
- [MEX maximizing](https://codeforces.com/problemset/problem/1294/D) Medium
- [Sum of Two Values](https://cses.fi/problemset/task/1640) Easy
- [Subarray Sums I](https://cses.fi/problemset/task/1660) Easy
- [Playlist](https://cses.fi/problemset/task/1141) Medium
- [Hard Process](https://codeforces.com/problemset/problem/660/C) Medium
- [Sum of Three Values](https://cses.fi/problemset/task/1641) Medium
- [Con đường Tùng Trúc (MINROAD)](https://oj.vnoi.info/problem/minroad) Medium
- [VCA](https://oj.vnoi.info/problem/olp_ct20_vca) Medium
