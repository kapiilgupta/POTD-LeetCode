# 2086. Minimum Number of Food Buckets to Feed the Hamsters

**LeetCode:** https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/

## Problem Summary

Given a string `s` containing hamsters (`H`) and empty cells (`.`), place the minimum number of food buckets so that every hamster has a bucket in an adjacent cell. A bucket can feed the hamster immediately to its left or right. If it is impossible to feed every hamster, return `-1`.

## Approach: Greedy + Tracking the Last Bucket Position

I used a greedy, left-to-right traversal. The variable `lastIdx` stores the position of the most recently placed bucket. This helps identify when the current hamster is already fed by a bucket placed for the previous hamster.

### 1. Initialize the answer and bucket position

- `ans` counts the number of buckets placed.
- `lastIdx` stores the index of the most recently placed bucket.
- It starts at `-2`, indicating that no bucket has been placed yet.

### 2. Traverse the string

For every index `i`:

- If `s[i]` is not `H`, no bucket is required for that position.
- If `s[i]` is a hamster, check whether `lastIdx == i - 1`.
- If this condition is true, a bucket immediately to the left already feeds the current hamster, so we can skip it.

### 3. Greedily choose a bucket position

If the current hamster is not already covered:

1. **Prefer the right cell:** If `i + 1 < s.size()` and `s[i + 1] == '.'`, place a bucket at `i + 1`.
2. **Otherwise, use the left cell:** If `i > 0` and `s[i - 1] == '.'`, place a bucket at `i - 1`.
3. **If neither side is available:** Return `-1`, because the current hamster cannot be fed.

Whenever a bucket is placed, increment `ans` and update `lastIdx` to the bucket's index.

The right-side preference is important: placing a bucket to the right can also feed a hamster at the next position. This can prevent placing an unnecessary second bucket.

### 4. Return the answer

If the traversal completes successfully, return `ans`, the minimum number of buckets placed.

## Example Walkthrough

Consider `s = "H.H"`:

| Index | Character | Decision | Buckets placed |
|---:|:---:|---|---:|
| 0 | H | Place a bucket at index 1 | 1 |
| 1 | . | Skip | 1 |
| 2 | H | Already fed by the bucket at index 1 | 1 |

The minimum number of buckets required is `1`.

## Complexity Analysis

Let `n` be the length of the string.

- **Time Complexity:** `O(n)` — the string is traversed once, and each position is processed in constant time.
- **Auxiliary Space Complexity:** `O(1)` — only a few variables are used.

## Boundary Check

The right-neighbor condition in the updated implementation is:

```cpp
if (i + 1 < s.size() && s[i + 1] == '.')
```

Checking `i + 1 < s.size()` ensures that the next character is accessed only when it is within the string's valid index range. This avoids the out-of-bounds access possible with the earlier condition `i < s.size()`.

## Key Takeaway

**A greedy left-to-right scan minimizes bucket placement by preferring the right adjacent empty cell and tracking the most recently placed bucket so that a bucket can serve neighboring hamsters whenever possible.**
