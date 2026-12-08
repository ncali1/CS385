# Max sum descent (dynamic programming)

Finds the path down a number triangle with the largest sum.

## What was changed

- Backtracking checked `jCoord == num_rows - 1` instead of the left edge, so it read outside the row and printed garbage values (`Values: [-136295648, ...]`).
- Parsing scanned characters until a space and ran past the end of every line (valgrind showed millions of invalid reads); it now uses a string stream and reports malformed rows.
- A trailing blank line in the file was read as a row and crashed; blank lines are skipped and Windows line endings handled.
- Memory is freed on every exit path.

## How it was checked

Test script: 100% (was 75%); valgrind clean.

Part of [CS385](../README.md).
