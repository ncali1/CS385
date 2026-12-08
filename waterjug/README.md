# Water jug puzzle (BFS)

Shortest sequence of pours to reach a goal state.

## What was changed

- Every BFS state and the visited table leaked; they are now freed.

## How it was checked

Test script 100%, and no leaks under AddressSanitizer (26 leak reports before).

Part of [CS385](../README.md).
