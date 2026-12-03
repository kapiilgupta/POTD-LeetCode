# 1203. Sort Items by Groups Respecting Dependencies

**LeetCode:** https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/

## Problem Summary

There are `n` items, each belonging to a group (or having no group initially), and a list of prerequisite items for every item. Return an ordering that satisfies all prerequisites while keeping items from the same group contiguous. If no valid ordering exists, return an empty vector.

## Approach: Two-Level Topological Sorting (Kahn's Algorithm)

I used **topological sorting on two directed graphs**:
1. An item-level graph to satisfy all item dependencies.
2. A group-level graph to maintain the ordering constraints between groups.

The key idea is to topologically sort both levels independently, then collect the items in their item-level order and append each group's items according to the group-level order.

### 1. Assign a unique group to every ungrouped item

Initially, items with `group[i] == -1` do not belong to any group.

I assign each such item a new, unique group ID using `m++`. This ensures that every item belongs to exactly one group and that originally ungrouped items are treated as separate groups.

### 2. Build the item dependency graph

Create a directed edge from `prev` to `i` for every prerequisite `prev` in `beforeItems[i]`.

This means item `prev` must appear before item `i`.

- `itemGraph` stores the directed edges.
- `itemIndegree` stores the number of incoming edges for each item.

### 3. Build the group dependency graph

While processing each item dependency, check whether the two items belong to different groups.

If `group[prev] != group[i]`, add a directed edge from the prerequisite item's group to the current item's group:

```cpp
groupGraph[prevItemGroup].push_back(currItemGroup);
groupIndegree[currItemGroup]++;
```

This captures the required ordering between groups whenever a dependency crosses group boundaries.

Dependencies within the same group are handled by the item-level graph and do not create a group-level edge.

### 4. Topologically sort both graphs

I use the same `topoSort()` function for both graphs. It implements **Kahn's Algorithm**:

1. Add all nodes with indegree zero to a queue.
2. Repeatedly remove a node from the queue and add it to the result.
3. Visit its outgoing neighbors and decrease their indegrees.
4. Whenever a neighbor's indegree becomes zero, add it to the queue.

If the number of processed nodes is smaller than the total number of nodes, the graph contains a cycle and no valid topological ordering exists.

I perform this process once for the item graph and once for the group graph. If either ordering is empty, the function returns an empty vector.

### 5. Group items according to their topological order

Traverse `itemOrder` and store each item in `groupToItemsInOrder[group[item]]`.

Because items are inserted while traversing the item-level topological order, their relative dependency order within each group is preserved.

### 6. Construct the final result

Traverse `groupOrder`. For each group, append all its stored items to the final result.

This places every group's items together while respecting the topological order between groups.

## Why This Works

The item graph guarantees that every item-level prerequisite is respected. The group graph guarantees that when a dependency goes from one group to another, the prerequisite group appears first.

Within each group, the items are collected in their item-level topological order. Finally, concatenating these group-wise lists in group topological order keeps each group contiguous.

If either graph contains a cycle, no valid ordering can satisfy the corresponding constraints, so returning an empty vector is correct.

## Complexity Analysis

Let:
- `n` be the number of items.
- `m'` be the total number of groups after assigning unique groups to previously ungrouped items.
- `E` be the total number of prerequisite relationships.

| Step | Time Complexity |
|---|---:|
| Assign groups | `O(n)` |
| Build item and group graphs | `O(n + m' + E)` |
| Topologically sort both graphs | `O(n + m' + E)` |
| Group items and build answer | `O(n)` |

**Overall time complexity:** `O(n + m' + E)`

**Auxiliary space complexity:** `O(n + m' + E)` for the adjacency lists, indegree arrays, queues, and intermediate group collections.

## Key Takeaway

**When a problem requires both dependency ordering and group contiguity, build two graphs: one for individual elements and another for their groups. Topologically sort both levels, then assemble the final order group by group.**
