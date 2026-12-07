---
title: Smallest Pair XOR
session: 8
order: 4
lesson: bit-manipulation
---

You are given n non-negative integers a₁ … aₙ. Find the smallest value of aᵢ ⊕ aⱼ over all pairs 1 ≤ i < j ≤ n, where ⊕ is bitwise XOR.

## Input

The first line holds T. Each test case has a line with n, then a line with a₁ … aₙ.

## Output

For each test case print the smallest XOR.

## Constraints

- 1 ≤ T ≤ 24
- 2 ≤ n ≤ 2·10⁵, and the sum of n over all test cases is at most 2·10⁵
- 0 ≤ aᵢ < 2³⁰

## Sample

```input
2
4
8 3 10 5
3
7 7 1
```

```output
2
0
```

In the first case 8 ⊕ 10 = 2.

Sort the array. The best pair is always two neighbours in sorted order: if x ≤ y ≤ z, then x ⊕ z is never smaller than both x ⊕ y and y ⊕ z, because the highest bit where x and z differ is also where one of the other pairs differs. So the answer is the minimum of a[i] ⊕ a[i + 1] after sorting. Taking the pair with the smallest difference is not enough: 7 and 8 differ by 1, but 7 ⊕ 8 = 15.
