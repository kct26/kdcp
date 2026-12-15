---
title: Game Theory
summary: Winning and losing positions, Nim, and Grundy values for sums of games.
---

Contest games are usually played by two players who move in turns, both play perfectly, and whoever cannot move loses. Such a game has no luck, so every position is either **winning** (the player to move can force a win) or **losing**. The task is to find which, without simulating every game.

## How it works

A position is **losing** if every move leads to a winning position for the opponent (in particular, if there is no move at all). It is **winning** if at least one move leads to a losing position. Compute positions from the end of the game backwards.

```array
sticks: 0 1 2 3 4 5 6 7 8
result: L W W W L W W W L
hl2 1:0 1:4 1:8
cap Take $1$, $2$ or $3$ sticks; who cannot move loses. Multiples of $4$ are losing (red): every move from them leaves a non-multiple, and from a non-multiple you can always move to one.
```

## Steps

### Winning and losing positions
`win[x]` is true if some move from $x$ reaches a position $y$ with `win[y]` false. **Complexity:** positions times moves.

```cpp
vector<int> moves = {1, 3, 4};
int n = 10;
vector<bool> win(n + 1, false);
for (int x = 1; x <= n; x++)
    for (int k : moves)
        if (k <= x && !win[x - k]) win[x] = true;
for (int x = 0; x <= n; x++) cout << (win[x] ? 'W' : 'L');   // LWLWWWWLWLW
```

### Nim
**Nim**: several piles; a move takes any positive number of stones from one pile. The first player loses exactly when the XOR of all pile sizes is $0$:

$$
a_1 \oplus a_2 \oplus \cdots \oplus a_n = 0.
$$

From XOR $0$ every move makes it non-zero, and from a non-zero XOR some move makes it $0$ again. **Complexity:** $O(n)$.

```cpp
vector<int> piles = {3, 4, 5};
int x = 0;
for (int p : piles) x ^= p;
cout << (x ? "first" : "second") << '\n';   // first: 3 ^ 4 ^ 5 = 2
```

### Grundy values
For a game where several independent parts are played at once, winning/losing is not enough. Give each position a **Grundy value**: the smallest non-negative number that is not the Grundy value of any next position (the **mex**). A position is losing exactly when its Grundy value is $0$. **Complexity:** positions times moves.

```cpp
// Grundy values when a move takes 1, 2 or 3 sticks
int n = 9;
vector<int> g(n + 1, 0);
for (int x = 1; x <= n; x++) {
    set<int> next;
    for (int k = 1; k <= 3 && k <= x; k++) next.insert(g[x - k]);
    int mex = 0;
    while (next.count(mex)) mex++;
    g[x] = mex;
}
for (int v : g) cout << v << ' ';   // 0 1 2 3 0 1 2 3 0 1
```

### Sum of games
By the **Sprague-Grundy theorem**, a position made of independent games behaves like Nim with piles equal to their Grundy values. So the player to move loses exactly when the XOR of the Grundy values is $0$.

## Example: Stick Game
**Problem.** A heap has $x$ sticks; a move removes $p_1$, $p_2$, …, or $p_k$ sticks. For every $x$ from $1$ to $n$, print W if the first player wins and L otherwise.

**Idea.** Exactly the winning/losing table: `win[x]` is true if some allowed $p$ leads to a losing `win[x - p]`. $O(nk)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> p(k);
    for (int& x : p) cin >> x;
    vector<bool> win(n + 1, false);
    for (int x = 1; x <= n; x++)
        for (int m : p)
            if (m <= x && !win[x - m]) {
                win[x] = true;
                break;
            }
    string s;
    for (int x = 1; x <= n; x++) s += win[x] ? 'W' : 'L';
    cout << s << '\n';
}
```

## Example: Nim Game II
**Problem.** Nim, but each move removes only $1$, $2$ or $3$ sticks from one heap. For each test, print who wins.

**Idea.** Each heap is an independent game, and from the Grundy snippet a heap of $a$ sticks has Grundy value $a \bmod 4$. By Sprague-Grundy, the first player wins exactly when the XOR of all $a_i \bmod 4$ is not $0$.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int x = 0;
        for (int i = 0; i < n; i++) {
            int a;
            cin >> a;
            x ^= a % 4;
        }
        cout << (x ? "first" : "second") << '\n';
    }
}
```

## Common mistakes
- Mixing up who moves: a position's value is always for the player about to move.
- XOR-ing the heap sizes when the moves are limited; XOR the Grundy values instead.
- Computing the mex over the wrong set, for example including positions that are not reachable in one move.
- Forgetting that a position with no moves is losing.

## Problems
- [Stones](https://atcoder.jp/contests/dp/tasks/dp_k) Easy
- [Stick Game](https://cses.fi/problemset/task/1729) Easy
- [Nim Game I](https://cses.fi/problemset/task/1730) Easy
- [Nim Game II](https://cses.fi/problemset/task/1098) Medium
- [Stair Game](https://cses.fi/problemset/task/1099) Medium
- [Grundy's Game](https://cses.fi/problemset/task/2207) Hard
