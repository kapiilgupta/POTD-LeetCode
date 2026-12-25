# 672. Bulb Switcher II

**LeetCode:** https://leetcode.com/problems/bulb-switcher-ii/

## Problem

There are n bulbs, initially on. Four buttons can toggle different groups of bulbs. Each button press toggles its corresponding bulbs. Return the number of distinct lighting configurations possible after exactly presses button presses.

## Approach: Mathematical Observation and Case Analysis

Instead of simulating all button sequences, this solution uses the fact that the bulbs' states repeat in a regular pattern.

### 1. Only the first three bulbs matter

The four buttons affect bulbs according to their positions:

- Button 1 toggles every bulb.
- Button 2 toggles bulbs at odd positions.
- Button 3 toggles bulbs at even positions.
- Button 4 toggles bulbs whose positions follow the 3k + 1 pattern.

For positions after the first three, the same toggle pattern repeats. Therefore, the first three bulbs are enough to distinguish all possible configurations, and the total number of distinct configurations cannot exceed 8.

### 2. Handle small values of n

- If presses is 0, no button is pressed, so only the initial configuration is possible.
- If n is 1, there are only 2 possible states for the single bulb once at least one press is available.
- If n is 2, one press can produce 3 distinct configurations; with at least two presses, all 4 configurations are possible.

### 3. Handle n >= 3

For at least three bulbs:

- With 1 press, the four buttons produce 4 distinct configurations.
- With 2 presses, 7 distinct configurations are possible.
- With 3 or more presses, all 8 configurations of the first three bulbs can be reached.

The number of distinct configurations stops increasing after three presses because pressing the same button twice cancels its effect, and button operations can be represented by their parity.

The implementation directly returns the corresponding count using constant-time conditions.

## Complexity Analysis

| Metric | Complexity |
|---|---:|
| Time | O(1) |
| Auxiliary Space | O(1) |

## Key Takeaway

The key is to avoid enumerating button sequences. Periodic toggle patterns reduce the problem to at most three representative bulbs, and parity means more than three presses cannot create additional distinct configurations.
