---
title: Divide and Conquer
summary: Split the problem in half, solve each half recursively, then combine the answers.
---

**Divide and conquer** splits the input into two halves, solves each half with the same function, and then combines the two answers. If combining takes $O(n)$, the whole algorithm takes $O(n \log n)$. Merge sort is the standard example, and its merge step can also count things that cross the middle, such as inversions.

## How it works

Each level of the recursion splits every piece in half, so there are $\log_2 n$ levels. On each level the combine steps together touch all $n$ elements once. That gives the recurrence

$$
T(n) = 2\,T\left(\frac{n}{2}\right) + O(n) = O(n \log n).
$$

```tree
("5 2 4 7 1 3 2 6" ("5 2 4 7" ("5 2" (5) (2)) ("4 7" (4) (7))) ("1 3 2 6" ("1 3" (1) (3)) ("2 6" (2) (6))))
cap Merge sort splits $8$ numbers down to single elements ($3$ levels), then merges the sorted halves back up.
```

## Steps

### Divide
Split the range $[l, r)$ at $m = \dfrac{l + r}{2}$. A range of length $0$ or $1$ is the base case. **Complexity:** $O(1)$.

### Conquer
Call the function on $[l, m)$ and on $[m, r)$. After the calls both halves are solved (for merge sort: sorted).

### Combine
Merge the two answers. For merge sort, walk through both sorted halves with two pointers and always take the smaller front element. **Complexity:** $O(r - l)$.

```cpp
vector<int> L = {2, 4, 5, 7}, R = {1, 2, 3, 6}, out;
int i = 0, j = 0;
while (i < (int)L.size() || j < (int)R.size()) {
    if (j == (int)R.size() || (i < (int)L.size() && L[i] <= R[j])) out.push_back(L[i++]);
    else out.push_back(R[j++]);
}
for (int x : out) cout << x << ' ';   // 1 2 2 3 4 5 6 7
```

## Example: Counting Inversions
**Problem.** An **inversion** is a pair $i < j$ with $a_i > a_j$. Count the inversions of an array of $n \le 2 \cdot 10^5$ numbers.

**Idea.** Every inversion is inside the left half, inside the right half, or crosses the middle. The first two kinds are counted by the recursive calls. For crossing pairs, use the merge: when $R_j$ is taken before the remaining left elements $L_i, \ldots$, all of those are bigger than $R_j$, so it forms $m - i$ inversions at once. Total $O(n \log n)$.

```array
L: 2 4 5 7
R: 1 2 3 6
hl 0:1 0:2 0:3 1:2
ptr 2 R[j] = 3
cap When $3$ from the right half is taken, the left half still holds $4, 5, 7$: three inversions with $3$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

long long inversions = 0;

void mergeSort(vector<int>& a, int l, int r) {   // sorts a[l, r)
    if (r - l <= 1) return;
    int m = (l + r) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m, r);
    vector<int> tmp;
    int i = l, j = m;
    while (i < m || j < r) {
        if (j == r || (i < m && a[i] <= a[j])) tmp.push_back(a[i++]);
        else {
            inversions += m - i;   // a[i..m) are all bigger than a[j]
            tmp.push_back(a[j++]);
        }
    }
    copy(tmp.begin(), tmp.end(), a.begin() + l);
}

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    mergeSort(a, 0, n);
    cout << inversions << '\n';
}
```

## Example: Painting Fence
**Problem.** A fence has $n$ planks with heights $a_i$. A brush stroke is 1 unit wide and either vertical (one whole plank) or horizontal (a row at one height, along consecutive planks). Find the least number of strokes to paint everything.

**Idea.** For the range $[l, r]$ there are two options. Paint each plank vertically: $r - l + 1$ strokes. Or paint horizontally up to the lowest plank $h$ ($h$ strokes, minus what is already painted below), which splits the range into pieces separated by planks of height exactly $h$; solve each piece recursively. Take the smaller option. Each call scans its range, and the depth is at most $n$, so it is $O(n^2)$ for $n \le 5000$.

```array
a: 2 2 1 2 1
range 0 1 piece
range 3 3 piece
cap The lowest plank has height $1$: one horizontal stroke, then the pieces $[2, 2]$ and $[2]$ are solved separately.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<long long> a;

long long solve(int l, int r, long long base) {   // planks l..r, already painted up to base
    if (l > r) return 0;
    long long low = *min_element(a.begin() + l, a.begin() + r + 1);
    long long strokes = low - base;
    for (int i = l; i <= r;) {
        if (a[i] == low) { i++; continue; }
        int j = i;
        while (j <= r && a[j] != low) j++;
        strokes += solve(i, j - 1, low);
        i = j;
    }
    return min(strokes, (long long)(r - l + 1));
}

int main() {
    int n;
    cin >> n;
    a.resize(n);
    for (auto& x : a) cin >> x;
    cout << solve(0, n - 1, 0) << '\n';
}
```

## Common mistakes
- Forgetting the base case, or splitting so that one half is empty forever (for example `m = l` when `r - l == 1`).
- A combine step slower than $O(n)$: then the total is no longer $O(n \log n)$.
- Counting crossing pairs with `int`: inversions can reach about $2 \cdot 10^{10}$.
- Creating big temporary vectors at every level when one shared buffer would do (slower, but still correct).

## Problems
- [Painting Fence](https://codeforces.com/problemset/problem/448/C) Medium
- [Masha and a Beautiful Tree](https://codeforces.com/problemset/problem/1741/D) Easy
- [Enemy is weak](https://codeforces.com/problemset/problem/61/E) Medium
- [Minimum Euclidean Distance](https://cses.fi/problemset/task/2194) Hard
