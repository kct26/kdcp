---
title: The Odd One Out
session: 8
order: 6
lesson: bit-manipulation
---

You are given n non-negative integers a₁ … aₙ. Exactly one value appears an odd number of times; every other value appears an even number of times. Find that value.

## Input

The first line holds T. Each test case has a line with n, then a line with a₁ … aₙ.

## Output

For each test case print the value that appears an odd number of times.

## Constraints

- 1 ≤ T ≤ 24
- 1 ≤ n ≤ 2·10⁵, and the sum of n over all test cases is at most 2·10⁵
- 0 ≤ aᵢ ≤ 10¹⁸
- Exactly one value appears an odd number of times.

## Sample

```input
2
5
4 7 4 7 7
3
1000000000000000000 5 5
```

```output
7
1000000000000000000
```

XOR all the numbers together. Since x ⊕ x = 0 and XOR can be done in any order, every value that appears an even number of times cancels out, and only the odd one is left. Values go up to 10¹⁸, so read and XOR them as `long long`. This needs no sorting and no `map`.
