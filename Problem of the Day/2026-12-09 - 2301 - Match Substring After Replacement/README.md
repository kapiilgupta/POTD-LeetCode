# 2301. Match Substring After Replacement

**LeetCode:** https://leetcode.com/problems/match-substring-after-replacement/

## Problem Summary

Given strings `s` and `sub`, along with a list of character mappings, determine whether some substring of `s` can be matched with `sub` using the allowed character replacements.

A character that already matches does not need any replacement. Every differing character must satisfy the mapping condition.

## Approach: Sliding Window by Substring Extraction + Reverse Mapping Hash Map

I used a direct window-checking approach. I generate every substring of `s` having the same length as `sub`, then check whether each character position satisfies the required matching relationship.

### 1. Build the Mapping Hash Map

I store the mappings in an `unordered_map<char, vector<char>>`.

For each mapping pair, the code inserts:

```cpp
m[i[1]].push_back(i[0]);
```

This intentionally builds a reverse lookup: each key stores the characters associated with it in the opposite direction. This representation is then used directly by the `check()` function when validating a candidate character against the corresponding character in `sub`.

### 2. Generate Every Possible Candidate Substring

If `sub` has length `n` and `s` has length `ms`, a valid candidate can start at any index from `0` through `ms - n`.

For each starting index, extract a substring of length `n`:

```cpp
string c = s.substr(i, sub.size());
```

Then pass this candidate, `sub`, and the mapping map to the `check()` helper.

### 3. Check a Candidate Character by Character

The `check()` function compares the candidate substring `c` with `sub` using an index `i`.

- If `c[i] == sub[i]`, the characters already match, so move to the next position.
- Otherwise, look for `c[i]` in the mapping map.
- If the key does not exist, the candidate cannot match.
- If it exists, scan its vector to find whether `sub[i]` is present.
- If the required character is not found, stop checking this candidate.

If all `n` positions pass, return `true`.

### 4. Return the Final Result

If any candidate substring passes the check, `matchReplacement()` returns `true`. If no candidate works, it returns `false`.

## Complexity Analysis

Let:

- `N` be the length of `s`.
- `M` be the length of `sub`.
- `K` be the number of mappings.

With the current vector-based mapping representation:

- **Mapping construction:** `O(K)`.
- **Candidate generation and checking:** There are `N - M + 1` candidate windows. Each candidate can require checking up to `M` positions, and a mismatch may scan a mapping vector.
- **Overall worst-case time:** `O(K + (N - M + 1) * M * K)`, since a mapping vector can contain up to `K` entries and may be scanned at each mismatching position.
- **Auxiliary space:** `O(K + M)` for the mapping vectors and the extracted candidate substring.

## Key Takeaway

**The approach checks every possible substring window and validates each position using a reverse-lookup hash map of character relationships. Extracting fixed-length windows and checking them one by one provides a straightforward way to test all possible matches.**
