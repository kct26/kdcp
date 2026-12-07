---
title: XOR Equals k
session: 8
order: 1
lesson: bit-manipulation
---

You are given n non-negative integers a₁ … aₙ and a number k. Count the segments [l, r] (1 ≤ l ≤ r ≤ n) with a_l ⊕ a_{l+1} ⊕ … ⊕ a_r = k, where ⊕ is bitwise XOR.

## Input

The first line holds T. Each test case has a line with n and k, then a line with a₁ … aₙ.

## Output

For each test case print the number of segments.

## Constraints

- 1 ≤ T ≤ 24
- 1 ≤ n ≤ 2·10⁵, and the sum of n over all test cases is at most 2·10⁵
- 0 ≤ aᵢ, k < 2³⁰

## Sample

```input
2
5 3
1 2 0 3 1
3 0
6 6 6
```

```output
4
2
```

In the first case the segments are [1, 2], [1, 3], [3, 4] and [4, 4].

XOR works like a sum here: with prefix XORs p₀ = 0 and pᵢ = pᵢ₋₁ ⊕ aᵢ, the segment [l, r] has XOR p_r ⊕ p_{l−1}. So it equals k exactly when p_{l−1} = p_r ⊕ k. Walk left to right, keep a `map` from prefix value to how many times it has appeared, and add the count of p_r ⊕ k at each step. The answer can reach about 2·10¹⁰, so use `long long`.
