# 1202. Smallest String With Swaps

**LeetCode:** https://leetcode.com/problems/smallest-string-with-swaps/

## Problem Summary

You are given a string `s` and pairs of indices that may be swapped any number of times. Find the lexicographically smallest string that can be obtained by performing these swaps.

Swaps can be chained: if index `a` can be swapped with `b`, and `b` with `c`, then all three indices belong to the same connected component and their characters can be rearranged among those positions.

## Approach: Disjoint Set Union (DSU) + Sorting

I used **Disjoint Set Union (Union-Find)** to group indices that are connected through the given swap pairs. Then, for each connected component, I sort its characters and place them back into the component's indices in ascending order.

### 1. Initialize DSU

- Each index initially belongs to its own component.
- `parent[i] = i` makes every index its own root.
- `rank` is initialized to zero and is used to keep the DSU trees balanced.

### 2. Merge all swappable index pairs

For every pair `[a, b]` in `pairs`, call `Union(a, b)`.

The `Union` function:
- Finds the roots of both indices using `find()`.
- Does nothing if they are already in the same component.
- Otherwise, merges the components using union by rank.

The `find()` function uses path compression, updating each visited node's parent to its root. This makes subsequent DSU operations very efficient.

### 3. Group indices by their component root

After processing all pairs, iterate over every index and use `find(i)` to determine its final component.

Store each index in an `unordered_map`:

- **Key:** component root.
- **Value:** all indices belonging to that component.

Every index in one component can exchange characters with every other index in that component through a sequence of allowed swaps.

### 4. Sort characters inside each component

For every component:

1. Collect the characters from the original positions in that component.
2. Sort those characters in ascending order.
3. Assign the sorted characters back to the component's indices.

The indices are collected while iterating from `0` to `n - 1`, so they are already in ascending order. Placing the smallest character at the smallest index, the next smallest at the next index, and so on, produces the lexicographically smallest arrangement for that component.

After processing every component, return the modified string.

## Why This Works

The given swap pairs define an undirected graph over the string indices. The connected components of this graph are exactly the groups of positions whose characters can be rearranged among themselves.

DSU identifies these connected components. Since any permutation of characters within one connected component is achievable through a sequence of swaps along its connections, sorting the component's characters and assigning them to its indices in increasing index order gives the smallest possible string for that component.

Different components cannot exchange characters, so independently minimizing every component minimizes the entire string.

## Complexity Analysis

Let:
- `n` be the length of the string.
- `m` be the number of allowed swap pairs.

| Step | Time Complexity |
|---|---:|
| Initialize DSU | `O(n)` |
| Process all pairs | `O(m · α(n))` |
| Group indices | `O(n · α(n))` |
| Collect and sort component characters | At most `O(n log n)` |
| Rebuild the string | `O(n)` |

**Overall time complexity:** `O(n log n + (n + m) · α(n))`

**Auxiliary space complexity:** `O(n)` for DSU, the component map, and temporary character strings.

Here, `α(n)` is the inverse Ackermann function, which grows extremely slowly.

## Key Takeaway

**Use DSU to identify groups of mutually swappable indices. Sort the characters within each group and place them back at the group's indices in ascending order to obtain the lexicographically smallest string.**
