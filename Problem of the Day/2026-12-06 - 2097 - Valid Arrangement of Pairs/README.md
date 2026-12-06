# 2097. Valid Arrangement of Pairs

**LeetCode:** https://leetcode.com/problems/valid-arrangement-of-pairs/

## Problem Summary

You are given directed pairs `[u, v]`. Arrange all pairs so that the second value of each pair is equal to the first value of the next pair.

Every given pair must be used exactly once. In graph terms, we need to find an Eulerian trail in a directed graph.

## Approach: Hierholzer's Algorithm (DFS + Degree Counting)

I used **Hierholzer's Algorithm** to find an Eulerian trail in the directed graph formed by the given pairs.

### 1. Build the directed graph

Treat every pair `[u, v]` as a directed edge from `u` to `v`.

- `adj[u]` stores all outgoing neighbors of node `u`.
- `outdegree[u]` counts outgoing edges.
- `indegree[v]` counts incoming edges.

The adjacency list stores each edge separately, so repeated pairs are also handled as distinct edges.

### 2. Find the correct starting node

For a directed Eulerian trail:

- The starting node has one more outgoing edge than incoming edges: `outdegree - indegree == 1`.
- The ending node has one more incoming edge than outgoing edges.
- All other nodes have equal incoming and outgoing degrees.

I initially use the first pair's starting node as a fallback. Then I scan the adjacency map and select the node whose outgoing degree exceeds its incoming degree by one, if such a node exists.

If the graph forms an Eulerian circuit, no node has this degree difference, and the first pair's starting node is a valid starting point.

### 3. Run DFS using Hierholzer's Algorithm

The `dfs(node)` function repeatedly processes unused outgoing edges:

1. Take the last neighbor from `adj[node]`.
2. Remove that edge from the adjacency list so it cannot be used again.
3. Recursively call DFS on the neighbor.
4. Once the current node has no remaining outgoing edges, append it to `eulerPath`.

The important detail is that a node is added to the path **after all its outgoing edges have been explored**. This postorder traversal builds the Eulerian trail in reverse.

### 4. Reverse the Euler path and build the answer

After DFS finishes, reverse `eulerPath` to obtain the correct traversal order.

For every pair of consecutive nodes in this path, create a directed pair:

```cpp
result.push_back({eulerPath[i], eulerPath[i + 1]});
```

This reconstructs the arrangement using every original edge exactly once.

## Why This Works

The degree conditions identify a valid starting point for an Eulerian trail. Hierholzer's Algorithm follows unused edges and appends vertices only after all reachable outgoing edges have been processed.

This postorder construction handles cycles and merges them into the trail at the appropriate positions. Reversing the resulting vertex sequence gives an Eulerian trail, and each consecutive pair of vertices represents one of the original directed edges.

## Complexity Analysis

Let `E` be the number of given pairs and `V` the number of distinct vertices.

| Operation | Time Complexity |
|---|---:|
| Build adjacency list and degree counts | `O(E)` |
| Find starting node | `O(V)` |
| Hierholzer DFS | `O(E)` |
| Reverse path and construct result | `O(E)` |

**Overall Time Complexity:** `O(V + E)`

**Auxiliary Space Complexity:** `O(V + E)` for the adjacency list, degree maps, Euler path, and recursion stack. The returned arrangement itself uses `O(E)` space.

## Key Takeaway

**A valid arrangement of directed pairs is an Eulerian trail. Use degree differences to find its starting vertex, then apply Hierholzer's Algorithm with DFS and postorder insertion to construct the trail.**
