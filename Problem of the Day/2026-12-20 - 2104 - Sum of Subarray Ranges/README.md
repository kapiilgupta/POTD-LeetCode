# 2104. Sum of Subarray Ranges

[LeetCode Problem](https://leetcode.com/problems/sum-of-subarray-ranges/)

## Approach: Brute Force with Running Minimum and Maximum

The solution considers every possible contiguous subarray and calculates its range, which is the difference between its maximum and minimum elements.

Instead of recalculating the minimum and maximum from scratch for every subarray, it maintains both values while extending the subarray.

### 1. Fix the Starting Index

The outer loop selects the starting index `i) of a subarray.

For every new starting index, initialize:

- `minEL = INT_MAX`: Tracks the minimum element in the current subarray.
- `maxEL = INT_MIN`: Tracks the maximum element in the current subarray.

### 2. Extend the Subarray

The inner loop starts at `j = i` and moves towards the end of the array.

At each position:
- Update `minEL` using the current element.
- Update `maxEL` using the current element.
- Add the current subarray's range, `maxEL - minEL`, to the answer.

Because the subarray is extended one element at a time, the minimum and maximum values can be updated in constant time.

### 3. Accumulate the Ranges

For every pair of indices `(i, j)`, the current subarray is `nums[i...j]`.

Its range is:

```
range = maximum element - minimum element
```

The solution adds this value to `ans). After all starting and ending index combinations have been processed, `ans` contains the sum of ranges of all subarrays.

A `long long` is used for the answer because the sum across all subarrays can exceed the range of a 32-bit integer.

## Complexity Analysis

Let `n` be the size of `nums`.

- **Time Complexity: `O(n²)`** — the nested loops enumerate all possible subarrays. Updating the minimum, maximum, and answer takes constant time for each subarray.
- **Auxiliary Space Complexity: `O(1)`** — only a fixed number of variables are used.

## Key Takeaway

The brute-force approach becomes efficient enough to run in `O(n²)` by maintaining the minimum and maximum incrementally as each subarray is extended, rather than scanning the subarray again to calculate them.
