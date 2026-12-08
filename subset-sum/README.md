# Subset Sum: Brute Force

Finds **every** subset of a set of integers that adds up to a target value.

**Course:** CS3012 · **Team:** Judy Al Imam, Dana Al Mounayer

## How it works

Each integer `mask` from `0` to `2ⁿ − 1` represents one subset: bit `i` set means element `i` is included. The program sums each subset and keeps the ones that match the target.

- **Time:** O(n · 2ⁿ), since there are 2ⁿ subsets and each one takes up to n additions
- **Space:** O(n) per subset, plus the matching subsets that are stored

The full analysis is in the [report](report.pdf).

## Run

```bash
g++ -std=c++17 -o subset_sum subset_sum.cpp
./subset_sum
# Enter number of elements: 5
# Enter the elements: 3 34 4 12 5
# Enter the target sum: 9
```
