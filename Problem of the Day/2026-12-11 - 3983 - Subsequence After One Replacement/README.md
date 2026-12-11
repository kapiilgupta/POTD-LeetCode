# 3983. Subsequence After One Replacement

**LeetCode:** https://leetcode.com/problems/subsequence-after-one-replacement/

## Problem Summary

Given two strings, `s` and `t`, determine whether `s` can become a subsequence of `t` after at most one character replacement in `t`.

The key idea is to check whether the characters of `s` can be matched in order in `t`, allowing one position in `t` to be used for the one replacement if a direct subsequence match is not already possible.

## Approach: Prefix and Suffix Matching + Gap Checking

I used two arrays, `pre` and `suf`, to store matching positions from the left and right. After building these arrays, I check whether there is a position in `t` between the matched prefix and suffix where the required character can be placed using the one allowed replacement.

### 1. Handle the Length Condition

Let:
- `n` be the length of `s`.
- `m` be the length of `t`.

If `n > m`, it is impossible for `s` to be a subsequence of `t`, even after one replacement, so return `false`.

### 2. Build the Prefix Matching Array

Create `pre(n, m)`.

For every index `i` in `s`, move the pointer `idx` forward in `t` until either:
- `t[idx] == s[i]`, or
- the end of `t` is reached.

If a match is found, store its index in `pre[i]` and increment `idx` so the next character of `s` is matched after the current one.

Thus, `pre[i]` stores the earliest position in `t` used to match `s[i]` while matching the prefix of `s` from left to right. If a character cannot be matched, its value remains `m`.

After this step, if `pre[n-1] < m`, the entire string `s` is already a subsequence of `t`, so return `true` immediately.

### 3. Build the Suffix Matching Array

If the complete prefix matching fails, create `suf(n, -1)` and start `idx` from the last index of `t`.

Traverse `s` from right to left. For each character:
- Move `idx` left until `t[idx] == s[i]` or the beginning of `t` is reached.
- If a match is found, store its position in `suf[i]` and decrement `idx` to continue matching the previous character.

Here, `suf[i]` stores the position in `t` used to match `s[i]` while matching the suffix of `s` from right to left. If no match is found, it remains `-1`.

### 4. Check Whether One Replacement Can Connect the Two Parts

Now try every index `i` of `s` as the character that may be matched using the one replacement.

For each index:

- `a` is the last position in `t` used by the prefix before `i`. If `i == 0`, use `-1`.
- `b` is the first position in `t` used by the suffix after `i`. If `i == n - 1`, use `m`.

The condition:

```cpp
if(a < b && (b - a > 1)) return true;
```

checks whether there is at least one position strictly between the matched prefix and suffix. That position can be used for the single replacement to match `s[i]`, while preserving the subsequence order.

If any index satisfies the condition, return `true`. Otherwise, return `false`.

## Complexity Analysis

Let `N` be the length of `s` and `M` be the length of `t`.

- **Time Complexity:** `O(N + M)`. The prefix pointer moves only forward through `t`, and the suffix pointer moves only backward through `t`. The final gap-checking loop takes `O(N)`.
- **Auxiliary Space:** `O(N)` for the `pre` and `suf` arrays.

## Key Takeaway

**Prefix and suffix matching help isolate the position where one replacement may be used. By checking whether there is a free position between the matched parts, the solution avoids trying every possible replacement and runs in linear time.**
