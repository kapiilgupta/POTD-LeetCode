# 3500. Minimum Cost to Divide Array Into Subarrays

[LeetCode Problem](https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/)

## Approach: Prefix Sums + Bottom-Up Dynamic Programming

The solution uses prefix sums to calculate range totals in constant time and a one-dimensional DP array to find the minimum cost of partitioning every suffix of the array.

The key idea is to decide where the first subarray ends. Once that segment is chosen, the remaining suffix can be solved independently using an already-computed DP state.

### 1. Build Prefix Sum Arrays

Two prefix sum arrays are constructed:

- `P[i]`: Sum of the first `i` elements of `nums`.
- `SC[i]`: Sum of the first `i` elements of `cost`.

Therefore:
- Sum of `nums[0...j-1]` is `P[j]`.
- Sum of `cost[i...j-1]` is `SC[j] - SC[i]`.
- Sum of `cost[i...n-1]` is `SC[n] - SC[i]`.

These prefix sums avoid repeatedly calculating segment sums.

### 2. Define the DP State

`dp[i]` represents the minimum total cost required to divide the suffix starting at index `i`, that is, `nums[i...n-1]`.

The base case is:

```cpp
dp[n] = 0;
```

When the starting index reaches `n`, no elements remain, so no additional cost is required.

### 3. Try Every Possible First Subarray

For each starting index `i`, iterate over every possible ending boundary `j`, where `i + 1 <= j <= n`.

This chooses the first subarray as `nums[i...j-1]`.

Its contribution in the transformed cost expression is:

```
P[j] * (SC[j] - SC[i])
```

After choosing this segment, the remaining elements start at index `j`, whose optimal cost is already stored in `dp[j]`.

There is also a `k` contribution for every remaining cost element in the suffix beginning at `i`:

```
add = k * (SC[n] - SC[i])
```

The transition implemented by the solution is therefore:

```
dp[i] = k * (SC[n] - SC[i])
        + min over j in [i+1, n] {
            P[j] * (SC[j] - SC[i]) + dp[j]
        }
```

The inner loop stores the minimum candidate in `best`, and then adds the common `add` contribution.

### 4. Compute States in Reverse Order

The outer loop processes `i` from `n - 1` down to `0`.

This order ensures that every `dp[j]` needed by the current state has already been calculated, because `j` is always greater than `i`.

Finally, `dp[0]` gives the minimum cost for partitioning the entire array.

## Complexity Analysis

Let `n` be the size of the input arrays.

- **Time Complexity: `O(n²)`** — prefix sums take `O(n)`; the nested DP loops consider all possible starting and ending boundaries, resulting in `O(n²)` transitions.
- **Auxiliary Space Complexity: `O(n)`** — two prefix sum arrays and one DP array, each of size `n + 1`, are maintained.

## Key Takeaway

Prefix sums make segment calculations constant time, while suffix-based bottom-up DP evaluates every possible first partition. By adding the common `k` contribution separately, the solution expresses the partition cost using a compact one-dimensional DP transition.
