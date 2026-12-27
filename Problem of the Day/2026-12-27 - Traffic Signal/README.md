# Traffic Signal

## Approach: Conditional Statements

This solution determines the traffic signal state directly from the given timer value using a sequence of conditional checks.

### Logic

1. If `timer == 0`, return `"Green"`.
2. If `timer == 30`, return `"Orange"`.
3. If the timer is greater than 30 and at most 90, return `"Red"`.
4. For every other value, return `"Invalid"`.

The conditions are checked in order, and the function returns as soon as one condition matches. This makes the implementation straightforward and avoids unnecessary iteration or extra data structures.

## Complexity Analysis

| Metric | Complexity |
|---|---:|
| Time | O(1) |
| Auxiliary Space | O(1) |

## Key Takeaway

The problem can be solved with constant-time range checks. Each possible timer category is handled explicitly using `if` conditions, with a final fallback for invalid values.
