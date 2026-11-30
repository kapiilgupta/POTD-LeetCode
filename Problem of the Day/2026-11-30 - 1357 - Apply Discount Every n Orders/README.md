# 1357. Apply Discount Every n Orders

**LeetCode:** https://leetcode.com/problems/apply-discount-every-n-orders/

## Problem Summary

Design a cashier system that knows the price of each product. For every customer, calculate the total bill from the requested products and quantities. Every `n`-th customer receives a fixed percentage discount.

## Approach: Hash Map + Customer Counter

I used an `unordered_map` to store product prices and a counter to keep track of how many customers have been served.

### 1. Store product prices in the constructor

The constructor receives product IDs and their corresponding prices. The map stores each product ID as a key and its price as the value. This provides average `O(1)` price lookups.

### 2. Count customers in `getBill()`

Every call to `getBill()` increments `customers`. The condition `customers % n == 0` identifies every `n`-th customer, so only those customers receive the discount.

### 3. Calculate the bill

For each requested product, multiply its price by the requested quantity and add it to the total:

```cpp
bill += (long long) price[product[i]] * amount[i];
```

The cast to `long long` makes the multiplication use a wider integer type and helps avoid intermediate integer overflow.

### 4. Apply the discount

For every `n`-th customer, return:

```cpp
bill * (100 - discount) / 100.0
```

Using `100.0` ensures the result is calculated as a floating-point value. For all other customers, return the original bill.

## Complexity Analysis

Let:
- `P` be the number of products supplied to the constructor.
- `K` be the number of product entries in one customer's bill.

| Operation | Time Complexity |
|---|---:|
| Constructor | `O(P)` average |
| `getBill()` | `O(K)` average |
| Price map storage | `O(P)` |

Each unordered-map insertion and lookup takes average `O(1)` time.

## Key Takeaway

**A hash map provides quick product-price lookup, while a simple counter tracks the discount schedule.** Each bill is calculated in one pass over the requested products.
