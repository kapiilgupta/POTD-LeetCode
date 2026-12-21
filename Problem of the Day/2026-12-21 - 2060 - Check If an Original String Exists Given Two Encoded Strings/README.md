# 2060. Check If an Original String Exists Given Two Encoded Strings

[LeetCode Problem](https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/)

## Approach: DFS + Memoization + Difference Tracking

The solution checks whether two encoded strings can represent the same original string. A digit sequence can represent a number of wildcard characters, and each digit sequence contains at most three digits.

The implementation uses DFS with memoization. Instead of explicitly constructing the decoded strings, it tracks how many unresolved wildcard characters are currently ahead in one string compared with the other.

### 1. DFS State

The recursive function is:

```cpp
dfs(i, j, d)
```

- `i`: Current index in string `a` (the first encoded string).
- `j`: Current index in string `b` (the second encoded string).
- `d`: Difference between the number of unmatched wildcard characters contributed by the two strings.

Interpretation of `d`:
- `d == 0`: Both sides are currently aligned.
- `d > 0`: The first string has `d` more wildcard characters available to match.
- `d < 0`: The second string has `-d` more wildcard characters available to match.

The goal is to consume both encoded strings while ending with `d == 0`.

### 2. Process the Current State

The transitions depend on the value of `d`.

**When `d == 0`:**
- If the current character in `a` is a digit, try expanding its numeric sequence using `expandA`.
- Otherwise, if the current character in `b` is a digit, try expanding it using `expandB`.
- If both current characters are letters, they must be equal. If they match, advance both indices.

**When `d > 0`:**
- The first string has extra wildcard positions.
- If the current character in `b` is a digit, expand it to adjust the difference.
- Otherwise, consume one character from `b` and reduce `d) by one, matching that character against an available wildcard from the first string.

**When `d < 0`:**
- The second string has extra wildcard positions.
- If the current character in `a` is a digit, expand it to adjust the difference.
- Otherwise, consume one character from `a` and increase `d) by one.

### 3. Expand Numeric Sequences

The helper functions `expandA` and `expandB` parse consecutive digits, considering one, two, or three digits at a time.

For each additional digit:
- Update the numeric value built so far.
- Try a recursive state with the corresponding index advanced.
- In `expandA`, add the parsed number to `d`.
- In `expandB`, subtract the parsed number from `d`.

This explores the possible interpretations of each consecutive digit sequence without explicitly expanding it into wildcard characters.

### 4. Memoization

The same state can be reached through different parsing choices, so the solution caches DFS results in `memo).

The state is encoded into a single index using:
- Current position `i).
- Current position `j).
- Offset difference `d + 1000), allowing the signed difference to be represented as a non-negative index.

Memo values:
- `0`: State has not been computed.
- `1`: State can lead to a valid match.
- `2`: State cannot lead to a valid match.

This prevents repeated exploration of the same state.

## Complexity Analysis

Let `n` and `m` be the lengths of the two encoded strings. The difference state is stored over the fixed offset range represented by the implementation.

- **Time Complexity: `O(n × m × D)`** — where `D` is the number of possible difference states. Each memoized state is evaluated at most once, and each state tries at most three digit-prefix expansions.
- **Auxiliary Space Complexity: `O(n × m × D)`** — for the memoization table, plus recursion stack space.

## Key Takeaway

DFS explores the possible interpretations of digit sequences, while the difference variable tracks unmatched wildcard positions between the two strings. Memoization ensures each combination of indices and difference is processed only once, avoiding repeated work.
