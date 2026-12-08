# Inversion counter (merge sort)

Counts inversions in O(n log n) and O(n^2).

## What was changed

- Reading input with no trailing newline looped forever (`char c` could not hold `EOF`).
- Your own `testinversion.sh` expected 5 inversions for `5 3 2 4 6 1`; the answer is 9 (the program was right). It also had a `{10000.. 1}` typo.

## How it was checked

Both test scripts: 100%.

Part of [CS385](../README.md).
