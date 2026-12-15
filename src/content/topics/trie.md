---
title: Trie
summary: A tree of strings where common prefixes share nodes; the binary version answers XOR queries.
---

A **trie** (prefix tree) stores a set of strings letter by letter: every node is a prefix, and strings with a common start share the same path. It answers "how many words start with this prefix?" and helps match many words against a text. Storing numbers bit by bit gives a **binary trie**, which finds the number with the largest XOR against a given one.

## How it works

The root is the empty prefix. Inserting a word walks down from the root, following (or creating) the child for each letter. Each node can store how many words pass through it or end at it.

```tree
(root (c (a (r (e)) (t))) (d (o (g))))
hl root c a t root-c c-a a-t
cap The words car, care, cat and dog. The path of "cat" is green; car, care and cat share the nodes for "c" and "ca".
```

## Operations

### `insert(s)`
Walk down from the root; create missing children. Count the words passing through each node. **Complexity:** $O(|s|)$.

### `countPrefix(p)`
Walk down along $p$; if a child is missing, the answer is $0$, otherwise it is the count stored at the last node. **Complexity:** $O(|p|)$.

```cpp
vector<array<int, 26>> next(1);   // node 0 is the root; 0 also means "no child"
vector<int> pass(1, 0);
auto insert = [&](const string& s) {
    int u = 0;
    for (char ch : s) {
        int c = ch - 'a';
        if (!next[u][c]) {
            next[u][c] = next.size();
            next.push_back({});
            pass.push_back(0);
        }
        u = next[u][c];
        pass[u]++;
    }
};
auto countPrefix = [&](const string& p) {
    int u = 0;
    for (char ch : p) {
        u = next[u][ch - 'a'];
        if (!u) return 0;
    }
    return pass[u];
};
for (string w : {"car", "care", "cat", "dog"}) insert(w);
cout << countPrefix("ca") << ' ' << countPrefix("car") << ' ' << countPrefix("x") << '\n';   // 3 2 0
```

### `maxXor(x)` (binary trie)
Insert numbers as $30$-bit strings, highest bit first. To maximize $x \oplus y$, walk down and at each bit prefer the child with the **opposite** bit of $x$; a $1$ in a higher bit beats everything below it. **Complexity:** $O(30)$ per operation.

```cpp
const int B = 30;
vector<array<int, 2>> ch(1, {0, 0});
auto insert = [&](int x) {
    int u = 0;
    for (int b = B - 1; b >= 0; b--) {
        int c = x >> b & 1;
        if (!ch[u][c]) {
            ch[u][c] = ch.size();
            ch.push_back({0, 0});
        }
        u = ch[u][c];
    }
};
auto maxXor = [&](int x) {
    int u = 0, res = 0;
    for (int b = B - 1; b >= 0; b--) {
        int c = x >> b & 1;
        if (ch[u][!c]) res |= 1 << b, u = ch[u][!c];   // the opposite bit gives a 1
        else u = ch[u][c];
    }
    return res;
};
vector<int> nums = {3, 10, 5, 25, 2, 8};
for (int x : nums) insert(x);
int best = 0;
for (int x : nums) best = max(best, maxXor(x));
cout << best << '\n';   // 28 = 5 ^ 25
```

## Example: Maximum Xor Subarray
**Problem.** Given $n \le 2 \cdot 10^5$ numbers, find the largest XOR of a subarray.

**Idea.** With prefix XORs $p_0 = 0, p_1, \ldots, p_n$, the XOR of $a_{l+1}, \ldots, a_r$ is $p_l \oplus p_r$. So for each $r$, find the best $p_l$ among the earlier prefixes with a binary trie, then insert $p_r$. $O(30n)$.

```cpp
#include <bits/stdc++.h>
using namespace std;

const int B = 30;
vector<array<int, 2>> ch(1, {0, 0});

void insert(int x) {
    int u = 0;
    for (int b = B - 1; b >= 0; b--) {
        int c = x >> b & 1;
        if (!ch[u][c]) {
            ch[u][c] = ch.size();
            ch.push_back({0, 0});
        }
        u = ch[u][c];
    }
}

int maxXor(int x) {
    int u = 0, res = 0;
    for (int b = B - 1; b >= 0; b--) {
        int c = x >> b & 1;
        if (ch[u][!c]) res |= 1 << b, u = ch[u][!c];
        else u = ch[u][c];
    }
    return res;
}

int main() {
    int n;
    cin >> n;
    int pre = 0, best = 0;
    insert(0);   // the empty prefix
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        pre ^= x;
        best = max(best, maxXor(pre));
        insert(pre);
    }
    cout << best << '\n';
}
```

## Example: Word Combinations
**Problem.** A string $s$ ($|s| \le 5000$) and a dictionary of $k$ distinct words. Count the ways to write $s$ as a sequence of dictionary words, modulo $10^9 + 7$.

**Idea.** `dp[i]` = the number of ways to build the suffix starting at $i$, with `dp[n] = 1`. From $i$, walk the trie along $s_i, s_{i+1}, \ldots$; every node where a word ends at position $j$ adds `dp[j + 1]`. The walk stops when the trie has no child, so each $i$ costs at most the longest word. $O(n \cdot \text{longest word})$.

```array
index 0
s: a b a b c .
dp: 2 0 1 0 1 1
hl 1:0
cap Words ab, abab, c, cb. From position $0$: "ab" leads to $dp[2] = 1$ and "abab" to $dp[4] = 1$, so $dp[0] = 2$.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    string s;
    int k;
    cin >> s >> k;
    vector<array<int, 26>> next(1);
    vector<bool> isWord(1, false);
    for (int w = 0; w < k; w++) {
        string t;
        cin >> t;
        int u = 0;
        for (char ch : t) {
            int c = ch - 'a';
            if (!next[u][c]) {
                next[u][c] = next.size();
                next.push_back({});
                isWord.push_back(false);
            }
            u = next[u][c];
        }
        isWord[u] = true;
    }
    int n = s.size();
    vector<long long> dp(n + 1, 0);
    dp[n] = 1;
    for (int i = n - 1; i >= 0; i--) {
        int u = 0;
        for (int j = i; j < n; j++) {
            u = next[u][s[j] - 'a'];
            if (!u) break;
            if (isWord[u]) dp[i] = (dp[i] + dp[j + 1]) % MOD;
        }
    }
    cout << dp[0] << '\n';
}
```

## Common mistakes
- Forgetting that `0` means "no child": this only works because no edge ever points back to the root, node $0$.
- Not reserving enough memory with fixed arrays: a trie can have up to (total length of all words) $+ 1$ nodes.
- In the binary trie, going from the lowest bit up: the highest bits must decide first.
- Forgetting to insert the empty prefix $0$ before the first query.

## Problems
- [Maximum Xor Subarray](https://cses.fi/problemset/task/1655) Easy
- [Vasiliy's Multiset](https://codeforces.com/problemset/problem/706/D) Medium
- [Word Combinations](https://cses.fi/problemset/task/1731) Medium
