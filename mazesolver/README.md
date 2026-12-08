# Maze solver (recursive backtracking)

Finds and marks a path through a text maze.

## What was changed

- The assignment was unfinished and did not compile (several TODO stubs). Implemented the stubs inside the given skeleton: finding the two openings on the border, the backtracking `solve`, `path_length`, `display_maze`, and a destructor that frees the maze (the old one called `delete[]` on `filename_.c_str()`).

## How it was checked

Test script: 12/12; valgrind clean.

Part of [CS385](../README.md).
