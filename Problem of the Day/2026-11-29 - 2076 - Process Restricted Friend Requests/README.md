# 2076. Process Restricted Friend Requests

**LeetCode:** https://leetcode.com/problems/process-restricted-friend-requests/

## Problem Summary

There are `n` people, initially in separate groups. A friend request between two people can be accepted only if accepting it does not cause any restricted pair of people to end up in the same connected group.

For every request, return `true` if it can be accepted and `false` otherwise. An accepted request permanently merges the two groups.

## Approach: Disjoint Set Union (DSU) + Restriction Checking

I used **Disjoint Set Union (Union-Find)** to efficiently maintain the connected groups while processing requests one by one.

### 1. DSU initialization

- `parent[i] = i` makes every person their own group initially.
- `rank` stores an approximate tree height and is used for union by rank.

### 2. Find operation with path compression

The `find(x)` lambda returns the representative (root) of the group containing `x`.

During traversal, it applies path compression by making each visited node point to its grandparent. This flattens the DSU trees and makes future find operations faster.

### 3. Process each friend request

For a request `[u, v]`:

1. Find the current group representatives `pu` and `pv`.
2. If `pu == pv`, both people are already in the same group. The request is accepted because it does not merge groups or create a new restriction conflict.
3. Otherwise, scan every restricted pair `[a, b]` and find their current representatives `x` and `y`.
4. Reject the request if the restricted pair's representatives are exactly the two groups that the request would merge:
   - `x == pu && y == pv`, or
   - `x == pv && y == pu`.
5. If no restriction connects these two groups, accept the request and merge them using `unite(u, v)`.

A rejected request does not change the DSU.

### 4. Union by rank

The `unite(a, b)` lambda first finds both roots. It attaches the lower-rank tree below the higher-rank tree. If both ranks are equal, it increments the rank of the new root.

## Why this works

A restriction is violated exactly when its two people become members of the same connected component.

Before merging the components of a request, the algorithm checks every restricted pair. If any restricted pair currently belongs to those two components, merging them would place that restricted pair in one component, so the request must be rejected.

If no such restricted pair exists, merging the two components cannot violate a restriction. Therefore, accepting precisely those requests that pass this check preserves all restrictions.

## Complexity Analysis

Let:
- `n` be the number of people,
- `r` be the number of restrictions,
- `q` be the number of friend requests.

With path compression and union by rank, each DSU operation takes amortized `O(α(n))) time, where `α` is the inverse Ackermann function.

| Operation | Complexity |
|---|---:|
| DSU initialization | `O(n)` |
| Checking one request | `O(r · α(n))` |
| Processing all requests | `O(q · r · α(n))` |
| **Total time** | **`O(n + q · r · α(n))`** |
| DSU auxiliary space | `O(n)` |
| Result vector | `O(q)` |

The algorithm uses `O(n + q)` auxiliary space including the returned answer vector, excluding the input arrays.

## Key Takeaway

**Use DSU to track evolving connected components, and validate every proposed merge against the restricted pairs before performing the union.** Path compression and union by rank keep component operations efficient.
