# Day 5: C++ Notes

## Prefix and postfix decrement in a while condition

- `q--` produces the old value for the condition, but still decrements q before the loop body runs.
- `--q` decrements q first and produces the new value for the condition.
- A `while` condition treats zero as false and any nonzero value as true.

Starting with `int q = 3` in each example:

```cpp
while (q--) {
    cout << q << ' ';  // Prints: 2 1 0
}
```

The condition tests 3, 2, 1, then 0. The body runs three times, and q ends at -1 because the final failed check also decrements it.

```cpp
while (--q) {
    cout << q << ' ';  // Prints: 2 1
}
```

The condition tests 2, 1, then 0. The body runs twice, and q ends at 0.

For a signed integer q initially >= 0, `while (q--)` runs exactly the original q times, provided the body does not change q or exit early. Do not replace it with `while (--q)`: if q starts at 0, the first test is -1, which is true.

The same old-value versus new-value rule applies to `i++` and `++i`. Used as standalone statements, both increment i by one; the difference matters when their expression value is used.
