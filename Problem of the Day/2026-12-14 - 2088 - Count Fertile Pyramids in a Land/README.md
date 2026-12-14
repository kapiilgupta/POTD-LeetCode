# 2088. Count Fertile Pyramids in a Land

[LeetCode Problem](https://leetcode.com/problems/count-fertile-pyramids-in-a-land/)

## Approach: Dynamic Programming (Two Directional Passes)

The solution uses a 2D DP table to count both **upright pyramids** and **inverse pyramids**. Instead of checking every possible pyramid independently, each cell stores how many additional pyramid levels can be formed with that cell as the apex.

### DP State

- `f[i][j]` represents the number of additional levels that can be extended from the fertile cell `(i, j)` in the direction currently being processed.
- A cell containing `0` is assigned `-1`, because it cannot be part of a fertile pyramid.
- Fertile cells on the relevant boundary are assigned `0`, since they cannot extend further in that direction.

## 1. Counting Upright Pyramids

The first traversal moves **from bottom to top**.

For every fertile cell that is not on the bottom row or either side boundary, the recurrence is:

```
f[i][j] = min(f[i+1][j-1],
              f[i+1][j],
              f[i+1][j+1]) + 1
```

The three cells directly below the current cell determine whether the next wider level can be formed. Taking their minimum ensures that all required positions are fertile and support the extension.

The value `f[i][j]` is added to `ans`. It counts all valid upright pyramid heights contributed by that apex.

## 2. Counting Inverse Pyramids

The second traversal moves **from top to bottom**.

This time, the three cells directly above the current cell are used:

```
f[i][j] = min(f[i-1][j-1],
              f[i-1][j],
              f[i-1][j+1]) + 1
```

The same DP table is reused because the second pass computes the values in the opposite direction. Each valid extension count is again added to `ans`, accounting for inverse pyramids.

## Why the Minimum of Three?

A pyramid expands by one cell on both sides at every level. Therefore, all three supporting positions in the adjacent row must be able to form the required structure. The minimum of their DP values gives the maximum number of levels that can safely be extended.

## Complexity Analysis

Let `m` be the number of rows and `n` be the number of columns.

- **Time Complexity: `O(m × n)`** — the grid is traversed twice, and each cell is processed in constant time.
- **Auxiliary Space Complexity: `O(m × n)`** — the DP table `f` has the same dimensions as the input grid.

## Key Takeaway

Two directional DP passes efficiently count both orientations: bottom-up for upright pyramids and top-down for inverse pyramids. Each cell's DP value summarizes how many valid pyramid levels can be built from it, avoiding repeated checks of complete pyramid shapes.
