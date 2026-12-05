# 3561. Resulting String After Adjacent Removals

**LeetCode:** https://leetcode.com/problems/resulting-string-after-adjacent-removals/

## Problem Summary

Given a string containing lowercase English letters, repeatedly remove the leftmost pair of adjacent characters that are consecutive in the alphabet, in either order. The alphabet is circular, so `'a'` and `'z'` are also considered consecutive.

Return the string that remains when no more such adjacent pairs can be removed.

## Approach: Stack Simulation Using a String

I used a string `st` as a stack to simulate the removals in a single traversal.

The idea is to maintain the characters that have not been removed yet. For each new character, only the last character already stored in `st` can form a newly relevant adjacent pair with it.

### 1. Initialize an empty result string

Start with:

```cpp
string st = "";
```

This string acts as a stack:
- `st.back()` gives the most recently retained character.
- `st.pop_back()` removes that character.
- `st += c` pushes the current character.

### 2. Traverse the input string

For every character `c` in `s`:

- If `st` is empty, append `c`.
- Otherwise, calculate the absolute difference between the last retained character and the current character:

```cpp
int diff = abs(st.back() - c);
```

### 3. Check whether the characters are consecutive

Two characters are consecutive in the circular alphabet when their ASCII difference is either:
- `1`: ordinary neighboring letters, such as `'a'` and `'b'`.
- `25`: the circular pair `'a'` and `'z'`.

If either condition is true, remove the last character from `st` and skip appending the current character:

```cpp
if(diff == 1 || diff == 25) {
    st.pop_back();
    continue;
}
```

Both characters are effectively removed.

If they are not consecutive, append the current character to `st`.

### 4. Return the remaining string

After processing every character, `st` contains the final string after all possible adjacent removals. Return it.

## Example Walkthrough

Consider:

```
s = "adcb"
```

| Current character | Stack before | Action | Stack after |
|---|---|---|---|
| `a` | `""` | Push `a` | `"a"` |
| `d` | `"a"` | Not consecutive, push `d` | `"ad"` |
| `c` | `"ad"` | `d` and `c` differ by 1, remove both | `"a"` |
| `b` | `"a"` | `a` and `b` differ by 1, remove both | `""` |

The resulting string is empty.

## Why This Works

The stack-like string always represents the remaining characters after processing the input prefix. When a new character arrives, it can only create a new removable pair with the last retained character.

If they are consecutive, removing both may expose another pair at the end of the stack. The next input character will be checked against that newly exposed character, so cascading removals are handled naturally without rescanning the string.

This simulates repeatedly removing the leftmost valid adjacent pair while processing each character only once.

## Complexity Analysis

Let `n` be the length of the input string.

- **Time Complexity:** `O(n)` — each character is processed once, with constant-time comparison, append, and pop operations.
- **Auxiliary Space Complexity:** `O(n)` — in the worst case, no characters are removed and the result string stores all `n` characters.

## Key Takeaway

**A string can be used as a stack to efficiently simulate adjacent removals. Compare each incoming character with the last retained character; pop when they are consecutive, otherwise append.**
