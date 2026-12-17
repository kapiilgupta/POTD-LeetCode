# 3872. Longest Arithmetic Sequence After Changing At Most One Element

[LeetCode Problem](https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/)

## Approach: Prefix and Suffix DP + Trying Each Replacement Position

The solution uses two DP arrays to precompute the longest arithmetic subarray ending at each index and starting at each index. It then considers the possibilities of using the one allowed replacement to extend an existing arithmetic subarray or connect arithmetic portions on both sides of a chosen index.

### 1. Build the Left DP Array

`L[i]` stores the length of the longest arithmetic subarray ending at index `i`.

- The first element has length `1`.
- The first two elements always form an arithmetic subarray of length `2`.
- For every index `i >= 2`, compare the two adjacent differences:
  - If `nums[i] - nums[i - 1]` equals `nums[i - 1] - nums[i - 2]`, extend the previous arithmetic subarray: `L[i] = L[i - 1] + 1`.
  - Otherwise, start a new arithmetic subarray of length `2`.

### 2. Build the Right DP Array

`R[i]` stores the length of the longest arithmetic subarray starting at index `i`.

This is the symmetric right-to-left calculation:

- The last element has length `1`.
- The last two elements form a subarray of length `2`.
- Compare the difference between `nums[i]` and `nums[i + 1]` with the next difference.
- If they match, extend the arithmetic subarray to the right; otherwise, keep the length as `2`.

### 3. Handle Replacement at an Endpoint or Extend One Side

The answer is first updated using the arithmetic subarrays already present in the array through `L`.

The loops using `L[i] + 1` and `R[i] + 1` account for using the one replacement to extend an arithmetic subarray by one element at its boundary. This covers cases where the replacement is used to extend from only one side.

### 4. Replace an Element Between Two Sides

Next, try every interior index `i` as the element to replace.

To make `nums[i - 1]`, the replaced value, and `nums[i + 1]` form an arithmetic sequence, the replacement must be their average. Therefore, the difference is:

```cpp
d = (nums[i + 1] - nums[i - 1]) / 2;
```

The difference must be an integer, so positions where `nums[i + 1] - nums[i - 1]` is odd are skipped.

For a valid midpoint:

- Start `left` and `right` at `1`, accounting for the replaced element itself on each side.
- Extend the left portion using `L[i - 1]` only when its ending difference equals `d`.
- Extend the right portion using `R[i + 1]` only when its starting difference equals `d`.
- Combine both portions and the replaced element:

```cpp
left + 1 + right
```

This considers the possibility of joining the arithmetic subarrays on both sides through the single replacement.

## Complexity Analysis

Let `n` be the length of `nums`.

- **Time Complexity: `O(n)`** — building the left and right DP arrays takes linear time, and each possible replacement position is checked once with constant-time work.
- **Auxiliary Space Complexity: `O(n)`** — the `L` and `R` arrays each store one value per input index.

## Key Takeaway

Prefix and suffix DP make it possible to know the best arithmetic subarray on either side of any index. By checking whether the two neighbours can be connected with an integer midpoint, the solution can efficiently evaluate replacing one interior element and joining both sides.
