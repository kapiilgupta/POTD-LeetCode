# 1201. Ugly Number III

**LeetCode:** https://leetcode.com/problems/ugly-number-iii/

## Problem Summary

Given four integers `n`, `a`, `b`, and `c`, find the `n`-th positive integer that is divisible by at least one of `a`, `b`, or `c`.

This solution contains two approaches:
1. Brute force by checking every number.
2. Binary search on the answer using the Inclusion-Exclusion Principle and LCM.

## Approach 1: Brute Force (Commented in Code)

The brute-force idea is to start from the smallest possible candidate, `min(a, b, c)`, and check consecutive integers.

For each number:
- Check whether it is divisible by `a`, `b`, or `c`.
- If it is not divisible by any of them, increment the candidate and continue checking.
- When a divisible number is found, one ugly number has been counted. Move to the next integer and repeat until all `n` numbers have been found.

The commented implementation uses `while(n--)` to repeat this process exactly `n` times.

### Complexity

Let `X` be the value of the answer. In the worst case, this approach checks every integer up to `X`.

- **Time:** `O(X)`
- **Auxiliary space:** `O(1)`

This approach is easy to understand but can be too slow when the answer is large.

## Approach 2: Binary Search + Inclusion-Exclusion Principle (Used)

Instead of checking every integer, binary search the smallest number `x` for which at least `n` valid numbers exist in the range `[1, x]`.

### 1. Count numbers divisible by each value

Among the integers from `1` to `x`:
- `x / a` are divisible by `a`.
- `x / b` are divisible by `b`.
- `x / c` are divisible by `c`.

Adding these counts directly counts numbers divisible by multiple values more than once.

### 2. Apply Inclusion-Exclusion

To correct the duplicate counting:
- Subtract numbers divisible by both `a` and `b`.
- Subtract numbers divisible by both `b` and `c`.
- Subtract numbers divisible by both `c` and `a`.
- Add numbers divisible by all three values back, because they were subtracted too many times.

A number is divisible by both `a` and `b` exactly when it is divisible by `lcm(a, b)). The same idea applies to the other pairs and to all three values.

Therefore, the count of valid numbers up to `x` is:

```cpp
inclusion = (x / a) + (x / b) + (x / c);

exclusion = (x / lcm(a, b))
          + (x / lcm(b, c))
          + (x / lcm(c, a));

all = x / lcm(a, lcm(b, c));

count = inclusion - exclusion + all;
```

The `gcd()` helper uses the Euclidean algorithm, and `lcm()` calculates the least common multiple using `(a / gcd(a, b)) * b`.

### 3. Binary search on the answer

- Initialize the search range with `st = min(a, b, c)` and `ed = 2,000,000,000`.
- Calculate the midpoint.
- Use Inclusion-Exclusion to count how many valid numbers are at most the midpoint.
- If the count is smaller than `n`, the midpoint is too small, so search the right half.
- Otherwise, the midpoint may be the answer, so keep it and search the left half.
- When the range converges, `st` is the smallest number containing at least `n` valid values.

The count is monotonic: increasing `x` can never decrease the number of valid values up to `x`. This property makes binary search possible.

## Complexity Analysis

Let `R = 2,000,000,000` be the upper bound used in the binary search.

| Part | Complexity |
|---|---:|
| One GCD / LCM calculation | `O(log(max(a, b, c)))` |
| Counting with Inclusion-Exclusion | `O(log(max(a, b, c)) + 1)` |
| Binary search iterations | `O(log R)` |
| **Overall time** | **`O(log R · log(max(a, b, c)))`** |
| Auxiliary space | `O(log(max(a, b, c))` due to recursive GCD |

The brute-force approach takes `O(X)` time and `O(1)` auxiliary space, where `X` is the answer.

## Important Implementation Note

The binary-search implementation uses `long long` for intermediate arithmetic and the fixed upper bound from the problem constraints. LCM calculations, especially the LCM of all three values, must remain within the range of signed 64-bit integers for this implementation to be safe. In a more defensive implementation, LCM values can be capped relative to the search bound to prevent overflow.

## Key Takeaway

**Binary search finds the smallest feasible answer, while Inclusion-Exclusion counts the numbers divisible by at least one of the three values without double-counting.** LCM converts simultaneous divisibility conditions into a single divisibility count.
