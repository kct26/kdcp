---
title: Stack
summary: Last in, first out, and the monotonic stack for nearest smaller or bigger values.
---

A **stack** is a pile: you can only add on top and take from the top, so the last element added is the first one out. Use it for brackets, expressions, undo history, and the monotonic stack trick.

## How it works

Think of a pile of plates. `push` puts a plate on top, `pop` removes the top plate, and `top` looks at it. Everything happens at one end, so every operation is $O(1)$.

```array
st: 3 8 5 .
hl 2
ptr 2 top
cap After `push(3)`, `push(8)`, `push(5)` the top is $5$. `pop()` would remove $5$ first.
```

## Operations

### `stack<int> st`
Declares an empty stack (header `<stack>`, included by `bits/stdc++.h`). **Complexity:** $O(1)$.

```cpp
stack<int> st;
cout << st.empty() << '\n';   // 1
```

### `st.push(x)`
Puts `x` on top. **Complexity:** $O(1)$.

```cpp
stack<int> st;
st.push(3);
st.push(8);
cout << st.top() << '\n';   // 8
```

### `st.top()`
Returns the top element without removing it. The stack must not be empty. **Complexity:** $O(1)$.

```cpp
stack<int> st;
st.push(4);
st.top() += 1;              // the top can be changed in place
cout << st.top() << '\n';   // 5
```

### `st.pop()`
Removes the top element (it returns nothing, so read `top()` first). **Complexity:** $O(1)$.

```cpp
stack<int> st;
st.push(1);
st.push(2);
int x = st.top();
st.pop();
cout << x << ' ' << st.top() << '\n';   // 2 1
```

### `st.size()` / `st.empty()`
The number of elements, and whether there are none. Always check `empty()` before `top()` or `pop()`. **Complexity:** $O(1)$.

```cpp
stack<int> st;
st.push(7);
while (!st.empty()) st.pop();
cout << st.size() << '\n';   // 0
```

## Example: Balanced Brackets
**Problem.** A string contains the brackets `()[]{}`. It is balanced if every opening bracket is closed by the matching bracket, in the right order. For example `{[()]}` is balanced and `([)]` is not.

**Idea.** Read the string from left to right. Push every opening bracket. For a closing bracket, the top of the stack must be the matching opening bracket: pop it; otherwise the string is not balanced. At the end the stack must be empty.

```array
s: { [ ( ) ] }
hl 3
ptr 3 i
cap At `)` the top of the stack is `(`, so they match and `(` is popped.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

bool balanced(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            char want = c == ')' ? '(' : c == ']' ? '[' : '{';
            if (st.empty() || st.top() != want) return false;
            st.pop();
        }
    }
    return st.empty();
}

int main() {
    cout << balanced("{[()]}") << ' ' << balanced("([)]") << '\n';   // 1 0
}
```

## Example: Nearest Smaller Values
**Problem.** For every position $i$ of an array, find the nearest position $j < i$ with $a_j < a_i$, or $0$ if there is none.

**Idea.** Checking every earlier position is $O(n^2)$. Instead keep a stack of positions whose values **increase** from bottom to top. Before handling $i$, pop every position with $a_j \ge a_i$: such a $j$ can never be the answer for $i$ or anything after it, because $i$ is closer and not bigger. What remains on top is the answer. Each position is pushed once and popped at most once, so the total is $O(n)$. This is the **monotonic stack**.

```array
index 1
a: 2 5 1 4 8 3
hl 2
hl2 3 4
ptr 5 i
cap At $a_6 = 3$ the stack holds positions $3, 4, 5$ (values $1, 4, 8$). Pop $8$ and $4$ (red); the answer is position $3$ (green).
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    stack<int> st;   // positions, values increasing from bottom to top
    for (int i = 1; i <= n; i++) {
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        cout << (st.empty() ? 0 : st.top()) << ' ';
        st.push(i);
    }
    cout << '\n';
}
```

## Common mistakes
- Calling `top()` or `pop()` on an empty stack: the program crashes or reads garbage.
- Expecting `pop()` to return the element: read `top()` first.
- In a monotonic stack, `>=` versus `>` decides whether equal values count as "smaller". Check which one the problem needs.
- Storing values instead of positions when the answer is a position.

## Problems
- [Transform the Expression](https://www.spoj.com/problems/ONP/) Easy
- [Stacks: Balanced Brackets](https://www.hackerrank.com/challenges/ctci-balanced-brackets/problem) Easy
- [MMASS](https://oj.vnoi.info/problem/mmass) Medium
- [Nearest Smaller Values](https://cses.fi/problemset/task/1645) Easy
- [Advertisement](https://cses.fi/problemset/task/1142) Medium
- [Longest Regular Bracket Sequence](https://codeforces.com/problemset/problem/5/C) Medium
- [Alternating Current](https://codeforces.com/problemset/problem/343/B) Medium
- [Mike and Feet](https://codeforces.com/problemset/problem/547/B) Medium
- [Maximum Xor Secondary](https://codeforces.com/problemset/problem/280/B) Medium
