# Lesson format

Every file in `topics/` follows this exact layout, so all lessons read the same way.

```
---
title: <Name>
summary: <one plain sentence>
---

<1–3 sentences: what it is and when to use it.>

## How it works
<short explanation, a small worked trace if it helps>

## Operations                      (data structures: one ### per operation)
### `name(args)`
<one sentence: what it does / returns.> **Complexity:** $O(...)$.
```cpp
<a few statements, results in comments: // 24>
```

## Steps                           (algorithms instead of "Operations": one ### per step or variant)

## Example: <Problem name>         (one or two, each a real problem)
**Problem.** <the task in plain words>

**Idea.** <why it works, step by step>

```cpp
<full program>
```

## Common mistakes
- <bullet list>

## Problems
- [Name](url) Easy|Medium|Hard
```

Rules

- Headings: `##` for sections, `###` for each operation or step. Operation headings are code: ``### `m.find(key)` ``.
- Complexity is always written `**Complexity:** $O(\log n)$.` at the end of the operation's sentence.
- Bold is used only for `**Problem.**`, `**Idea.**`, `**Complexity:**`, and a key term the first time it is defined.
- Variables and formulas go in `$...$`; C++ names, functions and literals in backticks.
- Code blocks are either a full program (starts with `#include`) or a few statements that would sit inside `main`; both are compiled by `judge/check_lessons.py`.
- Plain, short sentences. No "simply", no jokes.
