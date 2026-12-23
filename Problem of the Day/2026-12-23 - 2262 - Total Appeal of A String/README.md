# 2262. Total Appeal of A String

[LeetCode Problem](https://leetcode.com/problems/total-appeal-of-a-string/)

## Approaches Used

This solution includes both the brute-force approach (commented out) and the optimized approach based on tracking the last occurrence of each character.

## 1. Brute Force Approach

The brute-force method generates every possible substring and calculates its appeal, where the appeal is the number of distinct characters in that substring.

### Steps

1. Fix the starting index `i` of a substring.
2. Clear the `unordered_set` so it contains only characters from the current substring.
3. Extend the ending index `j` from `i` to the end of the string.
4. Insert `s[j]` into the set. Since a set stores distinct characters, its size is the appeal of the current substring.
5. Add the set size to the total answer.

### Complexity

- **Time Complexity: `O(n²)` average-case set operations — `O(n²)` substring extensions, with average constant-time insertion.**
- **Auxiliary Space Complexity: `O(26) = O(1)`** for the set of lowercase English letters.

This approach is too slow for the problem's larger input sizes, which is why the optimized method is used.

## 2. Optimized Approach: Contribution of Each Character

Instead of calculating the appeal of every substring separately, the optimized approach calculates how many substrings each character occurrence contributes to.

### Track the Last Occurrence

Maintain an array:

```cpp
vector<int> lastIdx(26, -1);
```

- Each position represents one lowercase English character.
- `lastIdx[c]` stores the most recent index where that character appeared.
- Initially, every entry is `-1), meaning the character has not appeared yet.

### Contribution at Each Index

Consider the character at index `i), and let its previous occurrence be `lastIdx[c]`.

The current occurrence makes this character newly present in every substring that:

- Starts after its previous occurrence, so the starting index has `i - lastIdx[c]` possible choices.
- Ends at index `i) or later, so the ending index has `n - i` possible choices.

Therefore, the number of substrings in which this occurrence introduces the character is:

```
(i - lastIdx[c]) * (n - i)
```

Add this contribution directly to the answer:

```cpp
ans += 1ll * (i - lastIdx[c]) * (n - i);
```

Then update `lastIdx[c]` to the current index, so the next occurrence of the same character uses this position as its previous occurrence.

Processing every character this way counts the contribution of each distinct character in every substring exactly once.

## Complexity Analysis of Optimized Approach

Let `n` be the length of the string.

- **Time Complexity: `O(n)`** — each character is processed once, and each update takes constant time.
- **Auxiliary Space Complexity: `O(1)`** — the last-occurrence array has a fixed size of 26.

## Key Takeaway

The optimized solution uses contribution counting: each character occurrence contributes to all substrings that include it but exclude its previous occurrence. Tracking the last index allows the total appeal to be calculated in one pass without generating substrings.
