# 3884. First Matching Character From Both Ends

**LeetCode:** https://leetcode.com/problems/first-matching-character-from-both-ends/

## Problem Summary

Given a string `s`, find the smallest index `i` such that the character at the front-side index and its mirrored position from the end are equal:

`s[i] == s[n - i - 1]`

Return that index. If no such index exists, return `-1`.

## Approach: Two Pointers (Moving Inward)

I used a two-pointer approach to compare characters symmetrically from both ends of the string.

### 1. Initialize two pointers

- `i = 0` starts at the beginning of the string.
- `j = s.size() - 1` starts at the last character.

### 2. Compare characters while moving inward

While `i <= j`:

1. Compare `s[i]` with `s[j]`.
2. If they are equal, return `i` immediately.
3. Otherwise, move both pointers inward: increment `i` and decrement `j`.

Since the left pointer moves from smaller indices to larger indices, the first match found is the smallest valid index.

The condition `i <= j` also handles odd-length strings: when both pointers meet at the middle character, that character matches itself, so the middle index is returned if no earlier match was found.

### 3. No match found

If the pointers cross without finding equal characters, return `-1`.

## Example Walkthrough

Consider `s = "abcacbd"`:

| `i` | `j` | `s[i]` | `s[j]` | Result |
|---:|---:|:---:|:---:|---|
| 0 | 6 | a | d | Not equal |
| 1 | 5 | b | b | Match |

The function returns `1`, which is the smallest matching index.

## Complexity Analysis

Let `n` be the length of the string.

- **Time Complexity:** `O(n)` — the two pointers move toward each other, checking at most half of the string's positions.
- **Auxiliary Space Complexity:** `O(1)` — only two pointer variables are used.

## Key Takeaway

**Use two pointers from opposite ends to compare mirrored characters. Returning immediately on the first match guarantees the smallest valid index, while moving inward avoids unnecessary comparisons.**
