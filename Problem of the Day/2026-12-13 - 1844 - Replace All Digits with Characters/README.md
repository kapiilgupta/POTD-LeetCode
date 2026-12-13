# 1844. Replace All Digits with Characters

**LeetCode:** https://leetcode.com/problems/replace-all-digits-with-characters/

## Problem Summary

You are given a string `s` containing lowercase English letters and digits. Every digit at an odd index must be replaced by a character obtained by shifting the letter immediately before it forward by that digit's value.

For example, if the previous character is `'a'` and the digit is `2`, the replacement character is `'c'`.

## Approach: In-Place Character Replacement

I solve the problem by traversing the string at odd indices and updating each digit directly using the character immediately before it.

### Steps

1. Start the loop from index `1`, because the first character is a letter and the digits appear at odd indices.
2. Increment the index by `2` in every iteration so that only odd positions are processed.
3. For each digit at index `i`, calculate its numeric value using:
   ```cpp
   s[i] - '0'
   ```
   This converts the digit character into its integer value.
4. Add that value to the previous character `s[i-1]`. Since lowercase letters are stored in consecutive character-code order, this shifts the previous letter forward by the required number of positions.
5. Store the resulting character directly in `s[i]`.

After processing all odd indices, return the modified string.

## Code Logic

```cpp
s[i] = s[i-1] + (s[i] - '0');
```

This single expression performs both operations:
- Converts the digit character into an integer.
- Shifts the previous letter forward by that many positions and stores the resulting character.

The string is modified in place, so no additional string or data structure is required.

## Complexity Analysis

Let `N` be the length of the string.

- **Time Complexity:** `O(N)` — the loop visits approximately half of the string's positions, which is linear time.
- **Auxiliary Space:** `O(1)` — the replacements are performed directly in the input string using constant extra space.

## Key Takeaway

**By using the fact that letters have consecutive character codes, each digit can be converted into an integer and added directly to the preceding character. Processing only odd indices makes the solution simple, in-place, and linear.**
