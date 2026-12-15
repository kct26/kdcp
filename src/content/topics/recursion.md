---
title: Recursion & Backtracking
summary: Solve a problem through smaller copies of itself; try choices and undo them.
---

A **recursive** function calls itself on a smaller version of the same problem, until the problem is so small that the answer is obvious. **Backtracking** uses recursion to try every choice: make a choice, solve the rest, then undo the choice and try the next one. Use it to generate all permutations or subsets, and to search when $n$ is small.

## How it works

Every recursive function needs a **base case** that stops the recursion, and a step that makes the problem smaller. For $n! = n \cdot (n - 1)!$ the base case is $0! = 1$. The calls form a tree:

```tree
("fact(3)" ("fact(2)" ("fact(1)" ("fact(0)"))))
hl "fact(0)"
cap `fact(3)` calls `fact(2)`, which calls `fact(1)`, which calls `fact(0) = 1`; then the answers come back up: $1, 1, 2, 6$.
```

In backtracking the tree branches: each node is a partial answer and each child is one more choice. The leaves are complete answers.

```tree
(start (1 ("1 2" ("1 2 3")) ("1 3" ("1 3 2"))) (2 ("2 1" ("2 1 3")) ("2 3" ("2 3 1"))) (3 ("3 1" ("3 1 2")) ("3 2" ("3 2 1"))))
cap Generating the permutations of $1, 2, 3$: choose the first number, then the second, then the last. The $6$ leaves are the answers.
```

## Steps

### Base case and recursive step
Write what the function returns, the smallest case, and how a bigger case uses smaller ones. **Complexity:** the number of calls times the work per call.

```cpp
function<long long(int)> fact = [&](int n) -> long long {
    if (n == 0) return 1;          // base case
    return n * fact(n - 1);        // smaller problem
};
cout << fact(10) << '\n';   // 3628800
```

### Choose, recurse, undo
Keep the current partial answer in a vector. For each possible choice: add it, recurse, then remove it so the next choice starts from the same state. **Complexity:** the number of leaves times the work per leaf, for example $O(n! \cdot n)$ for permutations.

```cpp
int n = 3;
vector<int> cur;
vector<bool> used(n + 1, false);
function<void()> gen = [&]() {
    if ((int)cur.size() == n) {              // a complete permutation
        for (int x : cur) cout << x;
        cout << ' ';
        return;
    }
    for (int x = 1; x <= n; x++)
        if (!used[x]) {
            used[x] = true; cur.push_back(x);    // choose
            gen();                                // recurse
            used[x] = false; cur.pop_back();      // undo
        }
};
gen();   // 123 132 213 231 312 321
```

### Pruning
Stop exploring a branch as soon as it cannot lead to a valid answer. This does not change the worst case on paper, but it often makes the search fast enough in practice.

```cpp
// subsets of {3, 5, 6, 7, 8} with sum exactly 13; stop when the sum is already too big
vector<int> a = {3, 5, 6, 7, 8};
int found = 0;
function<void(int, int)> go = [&](int i, int sum) {
    if (sum > 13) return;                    // prune
    if (i == (int)a.size()) { found += sum == 13; return; }
    go(i + 1, sum + a[i]);                   // take a[i]
    go(i + 1, sum);                          // skip a[i]
};
go(0, 0);
cout << found << '\n';   // 2: 5 + 8 and 6 + 7
```

## Example: Tower of Hanoi
**Problem.** There are $n$ disks on the left peg, largest at the bottom. Move them all to the right peg, one disk at a time, never putting a larger disk on a smaller one. Print the shortest list of moves.

**Idea.** To move $n$ disks from peg $a$ to peg $c$: move the top $n - 1$ disks to the middle peg $b$ (a smaller copy of the problem), move the biggest disk to $c$, then move the $n - 1$ disks from $b$ onto it. The number of moves is $2^n - 1$.

```tree
("move(3, 1→3)" ("move(2, 1→2)") ("disk 3: 1→3") ("move(2, 2→3)"))
hl "disk 3: 1→3"
cap Moving $3$ disks: two smaller moves of $2$ disks around one move of the biggest disk.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<pair<int, int>> moves;

void hanoi(int n, int from, int to, int other) {
    if (n == 0) return;
    hanoi(n - 1, from, other, to);
    moves.push_back({from, to});
    hanoi(n - 1, other, to, from);
}

int main() {
    int n;
    cin >> n;
    hanoi(n, 1, 3, 2);
    cout << moves.size() << '\n';
    for (auto [a, b] : moves) cout << a << ' ' << b << '\n';
}
```

## Example: Chessboard and Queens
**Problem.** Place $8$ queens on an $8 \times 8$ board so that no two attack each other; some squares are blocked (`*`). Count the ways.

**Idea.** Every row gets exactly one queen, so place them row by row. For row $r$, try each free column $c$ whose column and both diagonals are still empty. The cells on one diagonal share $r + c$; on the other they share $r - c$ (store $r - c + 7$ to keep it non-negative). Mark, recurse to row $r + 1$, then unmark.

```cpp
#include <bits/stdc++.h>
using namespace std;

string board[8];
bool col[8], diag1[15], diag2[15];
int ways = 0;

void place(int r) {
    if (r == 8) { ways++; return; }
    for (int c = 0; c < 8; c++) {
        if (board[r][c] == '*' || col[c] || diag1[r + c] || diag2[r - c + 7]) continue;
        col[c] = diag1[r + c] = diag2[r - c + 7] = true;     // choose
        place(r + 1);
        col[c] = diag1[r + c] = diag2[r - c + 7] = false;    // undo
    }
}

int main() {
    for (auto& row : board) cin >> row;
    place(0);
    cout << ways << '\n';
}
```

## Common mistakes
- No base case, or a step that does not make the problem smaller: infinite recursion and a crash.
- Forgetting to undo a choice, so later branches see a wrong state.
- Passing large vectors by value in every call; pass by reference.
- Very deep recursion (around $10^6$ levels) can overflow the stack; use a loop instead.

## Problems
- [Tower of Hanoi](https://cses.fi/problemset/task/2165) Easy
- [Creating Strings](https://cses.fi/problemset/task/1622) Easy
- [Chessboard and Queens](https://cses.fi/problemset/task/1624) Medium
- [a-Good String](https://codeforces.com/problemset/problem/1385/D) Medium
- [Grid Path Description](https://cses.fi/problemset/task/1625) Hard
