# 1992. Find All Groups of Farmland

[LeetCode Problem](https://leetcode.com/problems/find-all-groups-of-farmland/)

## Approach: Top-Left Corner Detection

The solution scans the grid row by row and column by column. It identifies the **top-left corner** of each rectangular farmland group, then finds the bottom-right corner by moving down and right.

### 1. Identify the Top-Left Corner

For each cell `(i, j)`, skip it when:
- `land[i][j] == 0`: the cell is not farmland.
- The cell directly above is farmland: `land[i - 1][j] == 1`.
- The cell directly to the left is farmland: `land[i][j - 1] == 1`.

If the current cell is farmland and neither its upper nor left neighbour is farmland, it is the top-left corner of a group. This works because every farmland group is rectangular and the groups are separated.

### 2. Find the Bottom-Right Corner

Once the top-left corner is found:
- Start with `r = i` and `c = j`.
- Move `r` downward while the cell in the same starting column remains farmland.
- Move `c` rightward while the cell in the same starting row remains farmland.

The resulting coordinates `(r, c)` represent the bottom-right corner. Store `{i, j, r, c}` in the answer.

### 3. Return the Result

Continue scanning the grid. Since each rectangular group has exactly one top-left corner, each group is added exactly once.

## Complexity Analysis

Let `m` be the number of rows and `n` be the number of columns.

- **Time Complexity: `O(m × n)`** — the grid is scanned once. The downward and rightward boundary walks are across farmland cells; because the groups are disjoint rectangles, these walks collectively remain within linear work relative to the grid size.
- **Auxiliary Space Complexity: `O(1)`** — excluding the output, only a few variables are used. The answer vector is not counted as auxiliary space.

## Key Takeaway

A rectangular group can be identified by its top-left corner. Checking the upper and left neighbours lets us detect that corner during a single grid traversal, after which the two boundary walks determine the group's bottom-right coordinates.
