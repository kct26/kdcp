---
title: Sum of Segment ANDs
session: 8
order: 5
lesson: bit-manipulation
---

You are given n non-negative integers a₁ … aₙ. For every segment [l, r] (1 ≤ l ≤ r ≤ n) take the bitwise AND a_l AND a_{l+1} AND … AND a_r. Print the sum of these values over all segments.

## Input

The first line holds T. Each test case has a line with n, then a line with a₁ … aₙ.

## Output

For each test case print the sum.

## Constraints

- 1 ≤ T ≤ 24
- 1 ≤ n ≤ 10⁵, and the sum of n over all test cases is at most 3·10⁵
- 0 ≤ aᵢ < 2³⁰

## Sample

```input
2
3
3 1 2
4
6 6 6 6
```

```output
7
60
```

In the first case the segments give 3, 1, 2, 3 AND 1 = 1, 1 AND 2 = 0 and 0, which add up to 7. In the second case all 10 segments have AND 6.

Count each bit on its own. Bit b is set in a segment's AND exactly when every element of the segment has bit b. Walking left to right, keep `run`, the number of consecutive elements ending here that have bit b. Exactly `run` segments end here with bit b set, so add `run · 2ᵇ` to the answer. The sum can reach about 5·10¹⁸, which still fits in `long long`.
