# 3530. Maximum Profit from Valid Topological Order

**LeetCode:** https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/

## Problem Summary

We are given a directed acyclic graph (DAG). Every node has a score, and we must arrange all nodes in a valid topological order. A node placed at position `p` contributes `score[node] * p` to the total profit.

The goal is to find the maximum profit among all valid topological orders.

## Approach: Bitmask Dynamic Programming + Topological Ordering

Since the number of nodes is small, we can represent the set of already placed nodes using a bitmask and use DP to explore all valid choices efficiently.

### 1. Store prerequisites using bitmasks

Create an array `pre` of size `n`, where `pre[i]` represents all direct predecessors of node `i`.

For every directed edge `u -> v`:

```cpp
pre[v] |= (1 << u);
```

This sets the bit corresponding to node `u` in the prerequisite mask of node `v`.

### 2. Define the DP state

Let:

- `mask` represent the set of nodes that have already been placed in the topological order.
- `dp[mask]` represent the maximum profit achievable after placing exactly the nodes represented by `mask`.

There are `2^n` possible masks.

Initialize:

```cpp
dp[0] = 0;
```

All other states start at `-1`, meaning they are unreachable.

### 3. Determine the next position

The number of nodes already placed is the number of set bits in `mask`.

Therefore, the next position in the ordering is:

```cpp
int pos = __builtin_popcount(mask) + 1;
```

### 4. Choose a valid next node

For each node `i`:

- Skip it if its bit is already set in `mask`.
- Check whether all its prerequisites have already been placed.

The prerequisite condition is:

```cpp
(pre[i] & mask) == pre[i]
```

If this is true, every predecessor of node `i` is included in the current mask, so node `i` can legally be placed next.

### 5. Transition to the next state

After placing node `i`, update the mask and calculate the profit contributed at the current position:

```cpp
int nmask = mask | (1 << i);
dp[nmask] = max(dp[nmask], dp[mask] + score[i] * pos);
```

We keep the maximum profit among all valid ways to reach the new state.

Because adding a node always increases the mask, iterating through masks in increasing order ensures that a state is processed after all its possible predecessor states have been considered.

### 6. Final answer

When every node has been placed, all bits are set:

```cpp
return dp[(1 << n) - 1];
```

This gives the maximum profit over all valid topological orders.

## Complexity Analysis

Let `N = 2^n` be the number of possible masks.

| Operation | Complexity |
|---|---:|
| Build prerequisite masks | O(E) |
| Number of DP states | O(2^n) |
| Try all nodes per state | O(n) |
| **Total Time** | **O(E + n × 2^n)** |
| **Auxiliary Space** | **O(2^n + n)** |

Here, `E` is the number of directed edges. The DP array uses `O(2^n)` space, while the prerequisite array uses `O(n)` space.

## Key Takeaway

The bitmask represents which nodes have already been scheduled. A node is eligible when all its prerequisites are present in that mask. DP then considers every valid next choice and retains the maximum profit for each state, finding the best valid topological ordering without explicitly generating every ordering.
