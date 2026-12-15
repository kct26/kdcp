---
title: 2-SAT
summary: Satisfy a list of two-variable "or" conditions using strongly connected components.
---

In **2-SAT** there are $n$ true/false variables and $m$ clauses like $(a \lor \lnot b)$: "$a$ is true or $b$ is false". Find values that make every clause true, or report that none exist. General SAT is very hard, but with two variables per clause it is solved in $O(n + m)$ with strongly connected components.

## How it works

The clause $(a \lor b)$ means: if $a$ is false then $b$ must be true, and if $b$ is false then $a$ must be true. So build an **implication graph** with a node for every literal ($x$ and $\lnot x$ for each variable) and the edges $\lnot a \to b$ and $\lnot b \to a$ for each clause. Following edges gives everything that is forced.

```graph
node a@0,0 b@2,0 ¬a@0,1 ¬b@2,1
edge ¬a>b ¬b>a a>b ¬b>¬a
hl ¬b>a a>b ¬b>¬a ¬a>b
cap Clauses $(a \lor b)$ and $(\lnot a \lor b)$. From $\lnot b$ every path leads to $b$, so $b$ must be true; $a$ can be anything.
```

There is a solution exactly when no variable has $x$ and $\lnot x$ in the same SCC (they would force each other). Then a solution is: $x$ is true when the SCC of $x$ comes **after** the SCC of $\lnot x$ in topological order.

## Steps

### Number the literals
Variable $i$ has node $2i$ for $x_i$ and node $2i + 1$ for $\lnot x_i$, so negation is `^ 1`. **Complexity:** $O(1)$.

### Add the clauses
For $(a \lor b)$ add $\lnot a \to b$ and $\lnot b \to a$. Other conditions become clauses: "$a$ must be true" is $(a \lor a)$, and "$a$ and $b$ differ" is $(a \lor b)$ plus $(\lnot a \lor \lnot b)$. **Complexity:** $O(1)$ per clause.

### SCCs and the answer
Run Kosaraju's algorithm: its components come out numbered in topological order. Check every variable, then set $x_i$ true when `comp[2i] > comp[2i+1]`. **Complexity:** $O(n + m)$.

## Example: Giant Pizza
**Problem.** $n$ family members and $m$ toppings ($n, m \le 10^5$). Each member has two wishes, like "+ 1 - 2": topping $1$ included **or** topping $2$ left out. Choose the toppings so that at least one wish of every member comes true, or print IMPOSSIBLE.

**Idea.** One variable per topping and one clause per member. Kosaraju with explicit stacks, since the graph has $2 \cdot 10^5$ nodes.

```cpp
#include <bits/stdc++.h>
using namespace std;

struct TwoSat {
    int n;
    vector<vector<int>> g, gr;   // implication graph and its reverse
    TwoSat(int n) : n(n), g(2 * n), gr(2 * n) {}
    void addClause(int a, int b) {   // literals: 2i is x_i, 2i+1 is not x_i
        g[a ^ 1].push_back(b), gr[b].push_back(a ^ 1);
        g[b ^ 1].push_back(a), gr[a].push_back(b ^ 1);
    }
    bool solve(vector<bool>& value) {
        int N = 2 * n;
        vector<int> order, comp(N, -1);
        vector<char> seen(N, 0);
        for (int s = 0; s < N; s++) {   // first pass: finish order
            if (seen[s]) continue;
            vector<pair<int, int>> st = {{s, 0}};
            seen[s] = 1;
            while (!st.empty()) {
                auto& [v, i] = st.back();
                if (i < (int)g[v].size()) {
                    int w = g[v][i++];
                    if (!seen[w]) seen[w] = 1, st.push_back({w, 0});
                } else {
                    order.push_back(v);
                    st.pop_back();
                }
            }
        }
        int c = 0;
        for (int i = N - 1; i >= 0; i--) {   // second pass on the reverse graph
            if (comp[order[i]] >= 0) continue;
            vector<int> st = {order[i]};
            comp[order[i]] = c;
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                for (int w : gr[v])
                    if (comp[w] < 0) comp[w] = c, st.push_back(w);
            }
            c++;
        }
        value.assign(n, false);
        for (int i = 0; i < n; i++) {
            if (comp[2 * i] == comp[2 * i + 1]) return false;
            value[i] = comp[2 * i] > comp[2 * i + 1];
        }
        return true;
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    TwoSat ts(m);
    for (int i = 0; i < n; i++) {
        char s1, s2;
        int t1, t2;
        cin >> s1 >> t1 >> s2 >> t2;
        int a = 2 * (t1 - 1) + (s1 == '-'), b = 2 * (t2 - 1) + (s2 == '-');
        ts.addClause(a, b);
    }
    vector<bool> value;
    if (!ts.solve(value)) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (int i = 0; i < m; i++) cout << (value[i] ? '+' : '-') << ' ';
    cout << '\n';
}
```

## Example: Ring Road 2
**Problem.** $n$ cities on a ring road and $m \le 100$ new roads, each between two cities. Each new road goes either inside or outside the ring, and roads on the same side must not cross. Choose sides, or print Impossible.

**Idea.** Variable $x_i$: road $i$ is inside. Two roads cross when their ends alternate around the ring; such roads must be on different sides: add $(x_i \lor x_j)$ and $(\lnot x_i \lor \lnot x_j)$. Print `i` or `o` for each road.

```cpp
#include <bits/stdc++.h>
using namespace std;

struct TwoSat {
    int n;
    vector<vector<int>> g, gr;
    TwoSat(int n) : n(n), g(2 * n), gr(2 * n) {}
    void addClause(int a, int b) {
        g[a ^ 1].push_back(b), gr[b].push_back(a ^ 1);
        g[b ^ 1].push_back(a), gr[a].push_back(b ^ 1);
    }
    bool solve(vector<bool>& value) {
        int N = 2 * n;
        vector<int> order, comp(N, -1);
        vector<char> seen(N, 0);
        for (int s = 0; s < N; s++) {
            if (seen[s]) continue;
            vector<pair<int, int>> st = {{s, 0}};
            seen[s] = 1;
            while (!st.empty()) {
                auto& [v, i] = st.back();
                if (i < (int)g[v].size()) {
                    int w = g[v][i++];
                    if (!seen[w]) seen[w] = 1, st.push_back({w, 0});
                } else {
                    order.push_back(v);
                    st.pop_back();
                }
            }
        }
        int c = 0;
        for (int i = N - 1; i >= 0; i--) {
            if (comp[order[i]] >= 0) continue;
            vector<int> st = {order[i]};
            comp[order[i]] = c;
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                for (int w : gr[v])
                    if (comp[w] < 0) comp[w] = c, st.push_back(w);
            }
            c++;
        }
        value.assign(n, false);
        for (int i = 0; i < n; i++) {
            if (comp[2 * i] == comp[2 * i + 1]) return false;
            value[i] = comp[2 * i] > comp[2 * i + 1];
        }
        return true;
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> a(m), b(m);
    for (int i = 0; i < m; i++) {
        cin >> a[i] >> b[i];
        if (a[i] > b[i]) swap(a[i], b[i]);
    }
    auto inside = [](int x, int l, int r) { return l < x && x < r; };
    TwoSat ts(m);
    for (int i = 0; i < m; i++)
        for (int j = i + 1; j < m; j++)
            if (inside(a[j], a[i], b[i]) != inside(b[j], a[i], b[i]) &&
                a[j] != a[i] && a[j] != b[i] && b[j] != a[i] && b[j] != b[i]) {   // they cross
                ts.addClause(2 * i, 2 * j);
                ts.addClause(2 * i + 1, 2 * j + 1);
            }
    vector<bool> value;
    if (!ts.solve(value)) {
        cout << "Impossible\n";
        return 0;
    }
    for (int i = 0; i < m; i++) cout << (value[i] ? 'i' : 'o');
    cout << '\n';
}
```

## Common mistakes
- Adding only one of the two implications of a clause.
- Mixing up the rule for the answer: with Kosaraju's numbering, $x$ is true when `comp[x] > comp[¬x]`; with Tarjan's numbering (reverse topological order) it is the other way round.
- Forgetting that "$a$ must be true" is the clause $(a \lor a)$, which adds the edge $\lnot a \to a$.
- Recursive DFS on $2 \cdot 10^5$ nodes; use explicit stacks.

## Problems
- [Giant Pizza](https://cses.fi/problemset/task/1684) Medium
- [The Road to Berland is Paved With Good Intentions](https://codeforces.com/problemset/problem/228/E) Medium
- [Ring Road 2](https://codeforces.com/problemset/problem/27/D) Hard
