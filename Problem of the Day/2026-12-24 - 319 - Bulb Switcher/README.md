# 319. Bulb Switcher

**LeetCode:** https://leetcode.com/problems/bulb-switcher/

## Problem
There are n bulbs, initially turned off. In round i, every i-th bulb is toggled. Return how many bulbs remain on after all rounds.

## Approach 1: Mathematical Observation (Optimized)

The submitted implementation directly returns sqrt(n).

A bulb at position x is toggled once for every divisor of x. Divisors normally occur in pairs, so most bulbs are toggled an even number of times and finish turned off.

A bulb is toggled an odd number of times only when its position is a perfect square, because its square-root divisor pairs with itself.

Therefore, the bulbs that remain on are exactly those at perfect-square positions: 1, 4, 9, 16, and so on.

The number of perfect squares not greater than n is floor(sqrt(n)).

## Approach 2: Brute Force Using Odd Number Subtraction

The commented implementation uses the identity:

1 + 3 + 5 + ... + (2k - 1) = k²

It repeatedly subtracts consecutive odd numbers from n:

1. Start with count = 1 and ans = 0.
2. While n >= 0, subtract count from n.
3. Increase count by 2 to get the next odd number.
4. Increment ans for each subtraction.
5. The loop performs one final subtraction that makes n negative, so --ans removes that extra count.

The number of complete odd-number subtractions before crossing below zero corresponds to the greatest integer k for which k² <= n, which is floor(sqrt(n)).

## Complexity Analysis

Let n be the number of bulbs.

| Approach | Time Complexity | Auxiliary Space |
|---|---:|---:|
| Mathematical observation | O(1) | O(1) |
| Odd-number subtraction | O(sqrt(n)) | O(1) |

## Key Takeaway

Only perfect-square positions remain on because only perfect squares have an odd number of divisors. This turns the simulation into a direct square-root calculation.
