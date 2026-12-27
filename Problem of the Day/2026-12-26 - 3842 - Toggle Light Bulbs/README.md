# 3842. Toggle Light Bulbs

**LeetCode:** https://leetcode.com/problems/toggle-light-bulbs/

## Problem

All bulbs are initially off. Each number in the input toggles the corresponding bulb. Return the bulb numbers that remain on, in ascending order.

## Approach: Sorting + Frequency Parity

The key observation is that toggling a bulb twice brings it back to its original state. Therefore:

- An even number of occurrences means the bulb ends **off**.
- An odd number of occurrences means the bulb ends **on**.

### Steps

1. Sort the `bulbs` array so that all occurrences of the same bulb number become consecutive. Sorting also ensures that the answer is produced in ascending order.
2. Initialize `curr` with the first bulb and `c = 1` to count its occurrences.
3. Traverse the sorted array from the second element:
   - If the current value equals `curr`, increment `c`.
   - Otherwise, the group for `curr` is complete. Add `curr` to the answer only if `c` is odd.
   - Start counting the new group by updating `curr` and resetting `c` to 1.
4. After the loop, process the final group separately because there is no next different value to trigger its processing.
5. Return the answer.

### Example

For `bulbs = [10, 30, 20, 10]`, sorting gives `[10, 10, 20, 30]`.

- Bulb 10 occurs twice, so it is off at the end.
- Bulb 20 occurs once, so it remains on.
- Bulb 30 occurs once, so it remains on.

The result is `[20, 30]`.

## Complexity Analysis

Let `N` be the number of elements in `bulbs`.

| Operation | Complexity |
|---|---:|
| Sorting | O(N log N) |
| Counting consecutive occurrences | O(N) |
| **Total Time** | **O(N log N)** |
| Auxiliary Space | O(1) excluding sorting implementation and output |

The sorting is performed in-place, and the scan uses only the variables `curr` and `c` to track the current group.

## Key Takeaway

Instead of simulating each bulb's on/off state, sort the input and use the parity of each bulb's frequency. Only values with odd frequencies are included in the final answer.
