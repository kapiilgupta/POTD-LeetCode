# 3545. Minimum Deletions for at Most K Distinct Characters

[LeetCode Problem](https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/)

## Approach: Frequency Counting + Greedy Sorting

The solution counts how often each lowercase English letter appears, sorts the character frequencies in ascending order, and then considers deleting the least frequent characters first. Removing a character with a smaller frequency costs fewer deletions.

### 1. Count Character Frequencies

A vector of 26 pairs is used:

- The first value stores the character.
- The second value stores its frequency.

For each character `c` in the string, calculate its alphabet index using `c - 'a'` and increment the corresponding frequency.

### 2. Sort by Frequency

Sort the 26 entries in ascending order of frequency. If two characters have the same frequency, sort them alphabetically.

After sorting, entries with zero frequency appear before characters that actually occur in the string. This places the least frequent present characters first among the non-zero entries.

### 3. Greedily Remove the Least Frequent Characters

Traverse the sorted frequency list:

- Skip entries that represent characters absent from the string.
- Add the current character's frequency to `ans`, treating that as the cost of deleting all occurrences of that character.
- Calculate `size = 25 - i`, which represents the number of entries after the current sorted position.
- Once `size <= k`, return the accumulated deletion count.

The greedy idea is to remove less frequent characters before more frequent ones, minimizing the number of deletions needed to reduce the number of distinct characters.

## Complexity Analysis

Let `n` be the length of the string.

- **Time Complexity: `O(n + 26 log 26)`** — counting frequencies takes `O(n)`, and sorting the fixed-size frequency vector takes `O(26 log 26)`. The final traversal takes constant time relative to the alphabet size.
- **Auxiliary Space Complexity: `O(1)`** — the frequency vector always contains 26 entries.

## Important Correctness Note

The submitted implementation adds the current frequency to `ans` before checking whether the remaining count is at most `k`. Consequently, when the original string already contains at most `k` distinct characters, it still deletes the least frequent present character before returning.

For the general problem constraints, an initial check that counts the distinct characters and returns `0` when that count is already at most `k` is needed. The `solution.cpp` file above preserves the submitted implementation exactly.

## Key Takeaway

Frequency counting followed by greedy sorting prioritizes deleting characters that occur least often. This reduces the number of deletions required when the string has more than `k` distinct characters.
