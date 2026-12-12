# 3732. Maximum Product of Three Elements After One Replacement

**LeetCode:** https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/

## Problem Summary

You are given an integer array `nums`. Exactly one element must be replaced with any integer in the range `[-100000, 100000]`. After the replacement, choose three elements at distinct indices and maximize their product.

## Approach: Greedy – Track the Two Largest Absolute Values

The key observation is that one of the three selected elements can be the replacement value. Since the replacement can be either `100000` or `-100000`, we can choose its sign to make the product positive (or keep it zero when the product of the other two elements is zero).

Therefore, the best possible answer is:

```
100000 * (largest absolute value) * (second-largest absolute value)
```

So, instead of sorting the array or checking every triplet, I find the two largest absolute values in a single traversal.

### 1. Maintain Two Variables

I use two variables:

- `a`: the largest absolute value encountered so far.
- `b`: the second-largest absolute value encountered so far.

Both are initialized to `0`.

### 2. Traverse the Array

For every element `x`:

1. Convert it to its absolute value using `abs(x)`, because the sign of the two original elements does not affect the maximum achievable magnitude.
2. If `x > a`, the current value becomes the largest. The previous largest value is shifted into `b`:
   - `b = a`
   - `a = x`
3. Otherwise, if `x > b`, update the second-largest value:
   - `b = x`

After processing the complete array, `a` and `b` contain the two largest absolute values.

### 3. Calculate the Maximum Product

Return:

```cpp
return a * b * 100000;
```

The factor `100000` represents the maximum absolute value allowed for the one replacement. Since the array contains at least three elements, we can choose two original elements with the largest absolute values and replace a third, distinct index with either `100000` or `-100000`, choosing the sign that maximizes the product.

## Complexity Analysis

Let `N` be the number of elements in `nums`.

- **Time Complexity:** `O(N)` — the array is traversed exactly once, and each element is processed in constant time.
- **Auxiliary Space:** `O(1)` — only two variables, `a` and `b`, are used to track the two largest absolute values.

## Key Takeaway

**The maximum product is obtained by choosing the two elements with the largest absolute values and using the one allowed replacement as the third element with magnitude `100000`. Tracking the top two absolute values in one pass gives an optimal linear-time, constant-space solution.**
