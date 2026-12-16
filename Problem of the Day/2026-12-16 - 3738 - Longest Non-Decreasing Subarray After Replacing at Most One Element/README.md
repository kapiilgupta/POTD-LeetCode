# 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element

[LeetCode Problem](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/)

## Approach: Space-Optimized Dynamic Programming

The goal is to find the longest contiguous non-decreasing subarray after replacing at most one element with any value.

Instead of maintaining separate prefix and suffix arrays, this solution tracks the necessary DP information using only a few variables while traversing the array from left to right.

### DP Variables

- `keep`: Length of the longest non-decreasing subarray ending at the previous index without using a replacement.
- `prevKeep`: Length of the longest non-decreasing subarray ending two positions before the current index. This is needed when the previous element is replaced and the two surrounding parts are joined.
- `changed`: Best length of a valid subarray ending at the previous index when at most one replacement has been used.
- `ans`: Maximum answer found so far.

### 1. Check Whether the Current Pair Is Ordered

For each index `i`, calculate:

```cpp
bool ordered = nums[i] >= nums[i - 1];
```

If the current value is greater than or equal to the previous value, the existing non-decreasing subarray can be extended. Otherwise, the current value can still form a length-two subarray by using the one allowed replacement on the previous element.

This gives the initial transition:

```cpp
int nextChanged = ordered ? changed + 1 : 2;
```

### 2. Try to Bridge the Two Sides

There is another possibility when `i >= 2`.

If:

```cpp
nums[i] >= nums[i - 2]
```

then the element at index `i - 1` can be replaced with a value that connects the non-decreasing subarray ending at `i - 2` to the current element.

The resulting length is:

```cpp
prevKeep + 2
```

We compare this possibility with the current `nextChanged` value and keep the maximum.

### 3. Update the Answer and DP States

At every index, update the answer using:
- `keep + 1`: Extend the previous unchanged non-decreasing run by allowing one replacement at its boundary.
- `nextChanged`: Best subarray ending at the current index after using at most one replacement.

Then shift the DP states forward:
- Store the old `keep` in `prevKeep`.
- Update `keep` according to whether the current adjacent pair is ordered.
- Store `nextChanged` in `changed` for the next iteration.

The algorithm only keeps the state needed for future transitions, so no DP array is required.

## Complexity Analysis

Let `n` be the size of `nums`.

- **Time Complexity: `O(n)`** — each element is processed once with constant-time transitions.
- **Auxiliary Space Complexity: `O(1)`** — only a fixed number of variables are maintained.

## Key Takeaway

The solution optimizes the usual prefix/suffix DP idea by retaining only the previous two unchanged-run states and the best state that has used one replacement. This achieves linear time with constant auxiliary space.
