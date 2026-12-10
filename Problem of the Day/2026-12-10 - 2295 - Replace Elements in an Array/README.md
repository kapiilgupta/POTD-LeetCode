# 2295. Replace Elements in an Array

**LeetCode:** https://leetcode.com/problems/replace-elements-in-an-array/

## Problem Summary

You are given an integer array `nums` and a list of replacement operations. Each operation `[old, new]` means that the element whose current value is `old` must be replaced with `new`.

Apply all operations in the given order and return the modified array.

## Approach 1: Brute Force (Linear Search)

This is the straightforward approach included in the commented section of my solution.

### Steps

1. Traverse the `operations` array one operation at a time.
2. For each pair `[old, new]`, scan `nums` from the beginning.
3. When `nums[i] == old` is found, replace it with `new`.
4. Use `break` because each operation replaces the one occurrence of the current value.
5. Continue with the next operation.

### Complexity Analysis

Let:
- `N` be the number of elements in `nums`.
- `K` be the number of operations.

- **Time Complexity:** `O(N * K)` — in the worst case, every operation scans the entire array.
- **Auxiliary Space:** `O(1)` — the brute-force approach uses no additional data structure.

## Approach 2: Optimized Using an Unordered Map

This is the main approach used in my submitted solution. Instead of searching the array for every operation, I maintain a hash map that stores each current value and its index in `nums`.

### Steps

#### 1. Store the Initial Indices

Create an `unordered_map<int, int>` where:
- The key represents an element's current value.
- The value represents that element's index in `nums`.

Build this mapping by traversing the array once:

```cpp
for(int i = 0 ; i < nums.size() ; i++) m[nums[i]] = i;
```

#### 2. Process Each Replacement Operation

For every operation `[old, new]`:

- Get the index of `old` directly from the map: `int idx = m[p[0]];`
- Replace the element at that index: `nums[idx] = p[1];`
- Remove the old value from the map: `m.erase(p[0]);`
- Store the new value with the same index: `m[p[1]] = idx;`

Updating the map after every operation keeps it synchronized with the current state of the array. This is important because later operations may refer to values created by earlier operations.

#### 3. Return the Updated Array

After all operations have been processed, return `nums`.

### Complexity Analysis

Let:
- `N` be the number of elements in `nums`.
- `K` be the number of operations.

- **Time Complexity:** `O(N + K)` on average — building the map takes `O(N)), and each operation uses average `O(1)` hash-map lookups and updates.
- **Auxiliary Space:** `O(N)` — the map stores the values and their corresponding indices.

## Key Takeaway

The brute-force approach searches the array for every operation. By maintaining a hash map of each value's current index and updating it after every replacement, the optimized approach avoids repeated linear searches and processes the operations in average constant time each.
