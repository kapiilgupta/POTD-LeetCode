# Minimum Lights

## Approach: Difference Array + Prefix Sum + Greedy

The solution first determines which positions are already covered by the available lights. It then scans the coverage information and counts the additional lights needed for uncovered positions.

### 1. Build coverage intervals with a difference array

For every position `i` where `lights[i] > 0`, calculate the interval illuminated by that light:

- `L = max(0, i - lights[i])`
- `R = min(n - 1, i + lights[i])`

The interval is clipped to remain inside the array.

Instead of marking every position in this interval individually, use a difference array:

- Increment `diff[L]` to mark where coverage starts.
- Decrement `diff[R + 1]` to mark where coverage ends.

This records all interval updates efficiently.

### 2. Build the covered array using a prefix sum

Traverse the difference array while maintaining the running sum `cur`.

- If `cur > 0`, at least one available light covers the current position.
- Otherwise, the position is not covered.

Store this result in `covered[i]`.

### 3. Greedily count additional lights

Traverse the `covered` array from left to right:

- If the current position is already covered, move to the next position.
- If it is uncovered, choose `place = min(n - 1, i + 1)` as the position for an additional light and increment `ans`.
- Calculate the rightmost position reached by this placement as `min(n - 1, place + 1)`.
- Continue scanning immediately after that range.

This avoids processing positions that are assumed to be covered by the newly counted light.

Finally, return `ans`.

## Complexity Analysis

Let `N` be the size of the `lights` array.

| Step | Time Complexity |
|---|---:|
| Build difference array | O(N) |
| Prefix sum and coverage construction | O(N) |
| Greedy traversal | O(N) |
| **Total Time** | **O(N)** |

**Auxiliary Space:** O(N), for the difference array and covered array.

## Key Takeaway

The solution combines interval updates using a difference array, prefix sums to identify covered positions, and a left-to-right greedy scan to count additional lights.
