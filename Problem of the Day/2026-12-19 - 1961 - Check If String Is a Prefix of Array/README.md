# 1961. Check If String Is a Prefix of Array

[LeetCode Problem](https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/)

## Approach: Sequential Character-by-Character Matching

The solution checks whether the string `s` can be formed by concatenating one or more consecutive words from the beginning of the `words` array.

Instead of creating a separate concatenated string, it compares the characters directly while traversing the words.

### 1. Maintain Three Pointers / Counters

- `i`: Current word index in the `words` array.
- `x`: Current character index in string `s`.
- `c`: Counts the number of characters successfully matched.

Initially, all three values are set to `0`.

### 2. Traverse Words from the Beginning

The outer `while` loop continues while:
- There are still words available.
- The entire string `s` has not yet been matched.

For each word, the inner loop visits its characters one by one.

### 3. Compare Characters

For every character `words[i][j]`, the solution checks:

- Whether `x` has already reached the length of `s`. If so, the current word contains extra characters beyond the end of `s`, so it cannot be an exact prefix concatenation and the function returns `false`.
- Whether the current word character equals `s[x]`. If they differ, the function immediately returns `false`.

When the characters match, increment both `x` and `c`.

After all characters in the current word are matched, move to the next word by incrementing `i`.

### 4. Check the Final Matched Length

After the loop ends, return:

```cpp
return c >= s.size();
```

Since the function returns immediately on any mismatch or if a word extends beyond the end of `s`, reaching at least `s.size()` matched characters means that the concatenation of the selected starting words matches `s) exactly.

## Complexity Analysis

Let `N` be the length of string `s`.

- **Time Complexity: `O(N)`** — at most `N` characters can be successfully matched; a mismatch or an extra character causes an immediate return.
- **Auxiliary Space Complexity: `O(1)`** — only three integer counters are used. No additional string or data structure is created.

## Key Takeaway

The prefix condition can be verified with a direct traversal. By matching each word's characters against `s` in order and stopping immediately on a mismatch or extra character, the solution avoids building a concatenated string and uses constant auxiliary space.
