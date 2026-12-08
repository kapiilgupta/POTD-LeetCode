# 2256. Minimum Average Difference

**LeetCode:** https://leetcode.com/problems/minimum-average-difference/

## Problem Summary

Given an integer array `nums`, choose an index `i` and split the array into two parts:

- The left part contains elements from index `0` to `i`.
- The right part contains elements from index `i + 1` to the end.

Calculate the average of each part using integer division, then find the absolute difference between the two averages. If the right part is empty, its average is considered `0`.

Return the index with the minimum average difference. If multiple indices have the same minimum difference, return the smallest index.

## Approach: Prefix Sum + Linear Traversal

I used a prefix sum array to efficiently calculate the sum of both partitions for every possible split. This avoids recalculating the sums from scratch at each index.

### 1. Build the Prefix Sum Array

Create a `pre` array where:

```cpp
pre[i] = pre[i - 1] + nums[i];
```

Each `pre[i]` stores the sum of all elements from index `0` through `i`.

I used `long long` for prefix sums to avoid integer overflow when accumulating large values.

### 2. Calculate the Two Averages

Traverse every index `i` and calculate:

**Left average:**

The left partition contains `i + 1` elements, and its sum is `pre[i]`.

```cpp
int first = pre[i] / (i + 1);
```

**Right average:**

When `i` is not the last index, the right partition sum is the total sum minus the prefix sum:

```cpp
int sec = (pre[n - 1] - pre[i]) / (n - i - 1);
```

If `i` is the last index, the right partition is empty, so its average is `0`.

### 3. Find the Minimum Difference

For each index, calculate the absolute difference:

```cpp
int diff = abs(first - sec);
```

Maintain two variables:

- `minVal`: the smallest average difference found so far.
- `minIdx`: the index where this minimum difference occurs.

Update them only when `diff < minVal`. Since indices are processed from left to right, keeping the first occurrence also handles ties by returning the smallest index.

### 4. Return the Result

After checking every index, return `minIdx`.

## Example Walkthrough

Consider:

```cpp
nums = [2, 5, 3, 9, 5, 3]
```

The prefix sum array is:

```
pre = [2, 7, 10, 19, 24, 27]
```

For index `i = 2`:

- Left partition: `[2, 5, 3]`
- Left average: `10 / 3 = 3`
- Right partition: `[9, 5, 3]`
- Right average: `17 / 3 = 5`
- Difference: `|3 - 5| = 2`

The algorithm performs this calculation for every index and returns the index with the smallest difference.

## Complexity Analysis

Let `n` be the number of elements in `nums`.

- **Time Complexity:** `O(n)` — building the prefix sum array takes `O(n)`, and checking all possible split indices takes another `O(n)`.
- **Auxiliary Space Complexity:** `O(n)` — the prefix sum array stores `n` elements.

## Key Takeaway

**Prefix sums allow us to calculate the sum of both partitions in constant time for each index. By combining this with a single traversal, we solve the problem in linear time instead of repeatedly calculating partition sums.**
