# 2301. Match Substring After Replacement

**LeetCode:** https://leetcode.com/problems/match-substring-after-replacement/

## Problem Summary

Given strings `s` and `sub`, along with a list of character mappings, determine whether some substring of `s` can be transformed into `sub` by applying the allowed character replacements.

A character that already matches does not need any replacement. Every differing character must be compatible with an allowed mapping.

## Approach: Sliding Window by Substring Extraction + Hash Map

I used a direct window-checking approach. I generate every substring of `s` having the same length as `sub`, then check whether each character position can match the corresponding character in `sub`.

### 1. Build the Mapping Hash Map

I store the mappings in an `unordered_map<char, vector<char>>`.

For each mapping pair, the code inserts:

```cpp
m[i[1]].push_back(i[0]);
```

This groups the mapped characters in a vector associated with each key character.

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
- If it exists, scan its vector to see whether `sub[i]` is present.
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

## Important Note About Mapping Direction

LeetCode defines each mapping pair as `[old, new]`, meaning a character `old` in the candidate substring can be replaced by `new` to match `sub`.

The submitted code currently stores each pair in reverse:

```cpp
m[i[1]].push_back(i[0]);
```

and then checks whether `sub[i]` appears in `m[c[i]]`. This reverses the replacement direction relative to the problem statement. To implement the stated replacement rule, the map should instead store `m[i[0]].push_back(i[1])`.

The solution file is kept exactly as submitted; this note highlights the direction issue rather than silently changing the implementation.

## Key Takeaway

**The approach checks every possible substring window and validates each position using a hash map of allowed character relationships. Care must be taken to store mappings in the same direction as the replacement operation described by the problem.**
