# 2053. Kth Distinct String in an Array

**LeetCode:** https://leetcode.com/problems/kth-distinct-string-in-an-array/

## Problem

Given an array of strings `arr` and an integer `k`, return the k-th string that appears exactly once in the array. Distinct strings must be considered in their original array order. If fewer than `k` distinct strings exist, return an empty string.

## Approach: Frequency Counting + Original-Order Traversal

The solution uses an `unordered_map` to count the frequency of every string, followed by a second traversal to locate the k-th string whose frequency is exactly one.

### 1. Count the frequency of each string

Create an unordered map `m` where each string is mapped to its number of occurrences.

```cpp
unordered_map<string, int> m;
for (string &i : arr) m[i]++;
```

After this traversal, `m[i] == 1` means that string occurs exactly once in the array.

### 2. Find the k-th distinct string in input order

Traverse `arr` again from left to right and maintain a counter `c`.

- If the current string has frequency one, increment `c`.
- When `c == k`, return the current string immediately.
- Repeated strings are skipped because their frequency is greater than one.

The second traversal preserves the original order, which is important because the question asks for the k-th distinct string in that order.

### 3. Handle the case when fewer than k strings are distinct

If the traversal finishes without finding the k-th distinct string, return an empty string:

```cpp
return "";
```

## Complexity Analysis

Let `N` be the number of strings in the array and `L` be the maximum string length.

| Operation | Complexity |
|---|---:|
| Frequency counting | O(N × L) average |
| Second traversal | O(N × L) worst case |
| **Total Time** | **O(N × L) average** |
| **Auxiliary Space** | **O(N × L)** |

The map stores up to `N` strings, with their contents contributing to the space usage. Hash-map operations are average-case constant time apart from the cost of hashing and comparing strings.

## Key Takeaway

Use frequency counting to identify strings that occur exactly once, then traverse the original array to preserve their order and return the k-th such string.
