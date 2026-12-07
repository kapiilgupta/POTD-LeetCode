# 2086. Minimum Number of Food Buckets to Feed the Hamsters

**LeetCode:** https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/

## Problem Summary

Given a string `s` containing hamsters (`H`) and empty cells (`.`), place the minimum number of food buckets so that every hamster has a bucket in an adjacent cell. A bucket can feed the hamster immediately to its left or right. If it is impossible to feed every hamster, return `-1`.

## Approach: Greedy + Tracking the Last Bucket Position

I used a greedy, left-to-right traversal. The variable `lastIdx` stores the position of the bucket placed most recently, so a hamster can be skipped if it is already covered by that bucket.

### 1. Initialize the answer and bucket position

- `ans` counts the buckets placed.
- `lastIdx` stores the index of the most recently placed bucket.
- It starts at `-2`, indicating that no bucket has been placed yet.

### 2. Traverse the string

For each position `i):

- If `s[i]` is not `H`, no bucket is needed for that position.
- If it is a hamster, first check whether `lastIdx == i - 1`. If so, a bucket immediately to its left already feeds it, so continue without placing another bucket.

### 3. Greedily choose a bucket position

If the current hamster is not already covered:

1. Prefer placing a bucket at `i + 1), if that cell is empty.
2. Otherwise, place a bucket at `i - 1), if that cell is empty.
3. If neither adjacent cell is available, return `-1`, because this hamster cannot be fed.

Whenever a bucket is placed, increment `ans` and update `lastIdx` to the bucket's position.

The right-side preference is greedy: placing a bucket to the right can also feed a hamster that appears next, potentially avoiding an additional bucket.

### 4. Return the answer

After processing all hamsters, return `ans`, the number of buckets placed.

## Example Walkthrough

Consider `s = "H.H"`:

| Index | Character | Decision | Buckets placed |
|---:|:---:|---|---:|
| 0 | H | Place a bucket at index 1 | 1 |
| 1 | . | Skip | 1 |
| 2 | H | Already fed by the bucket at index 1 | 1 |

The minimum number of buckets is `1`.

## Complexity Analysis

Let `n` be the length of the string.

- **Time Complexity:** `O(n)` — the string is traversed once and each position is processed in constant time.
- **Auxiliary Space Complexity:** `O(1)` — only a few variables are used.

## Important Code Note

The submitted condition `i < s.size() && s[i+1] == '.'` does not safely check the right neighbor: when `i == s.size() - 1`, the condition is true and `s[i+1]` is out of bounds. The intended boundary check is `i + 1 < s.size()`.

The implementation above is preserved exactly as submitted; this note documents the boundary issue rather than silently changing the solution.

## Key Takeaway

**A greedy left-to-right scan can minimize bucket placement by preferring the right adjacent empty cell and remembering the most recently placed bucket to avoid feeding the same hamster twice.**
