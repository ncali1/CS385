# CS 385 - Algorithms (C++)

Programming assignments on recursion, divide and conquer, dynamic programming, BFS/backtracking and red-black trees. Each folder has a makefile and the course's test script.

## How to run

```bash
cd sieve && make && ./sieve
bash test_sieve-1.sh     # each folder's test script builds and tests the program
```

## Projects

| Project | Changes | Checked |
|---|---|---|
| [Max sum descent (dynamic programming)](maxdescent/) | 4 fixes | Test script: 100% (was 75%); valgrind clean. |
| [Maze solver (recursive backtracking)](mazesolver/) | 1 fix | Test script: 12/12; valgrind clean. |
| [Water jug puzzle (BFS)](waterjug/) | 1 fix | Test script 100%, and no leaks under AddressSanitizer (26 leak reports before). |
| [Inversion counter (merge sort)](inversioncounter/) | 2 fixes | Both test scripts: 100%. |
| [Quickselect](quickselect/) | 1 fix | Test script: 100%. |
| [Red-black tree](RBTree/) | none needed | Test script: 100%. |
| [Sieve of Eratosthenes](sieve/) | none needed | Test script: 100%. |
| [Newton's method square root](sqrt/) | none needed | Test script: 22/22. |
| [Stair climber (recursion)](stairclimber/) | none needed | Test script: 100%. |
| [Student records](student/) | none needed | Test script: 100%. |
| [Unique characters (bit vector)](unique/) | none needed | Test script: 100%. |

## Changes in detail

The original code and structure were kept; each item below says what was wrong and what was done.

### Max sum descent (dynamic programming)

Folder: [`maxdescent/`](maxdescent/)

Finds the path down a number triangle with the largest sum.

- Backtracking checked `jCoord == num_rows - 1` instead of the left edge, so it read outside the row and printed garbage values (`Values: [-136295648, ...]`).
- Parsing scanned characters until a space and ran past the end of every line (valgrind showed millions of invalid reads); it now uses a string stream and reports malformed rows.
- A trailing blank line in the file was read as a row and crashed; blank lines are skipped and Windows line endings handled.
- Memory is freed on every exit path.

*Checked:* Test script: 100% (was 75%); valgrind clean.

### Maze solver (recursive backtracking)

Folder: [`mazesolver/`](mazesolver/)

Finds and marks a path through a text maze.

- The assignment was unfinished and did not compile (several TODO stubs). Implemented the stubs inside the given skeleton: finding the two openings on the border, the backtracking `solve`, `path_length`, `display_maze`, and a destructor that frees the maze (the old one called `delete[]` on `filename_.c_str()`).

*Checked:* Test script: 12/12; valgrind clean.

### Water jug puzzle (BFS)

Folder: [`waterjug/`](waterjug/)

Shortest sequence of pours to reach a goal state.

- Every BFS state and the visited table leaked; they are now freed.

*Checked:* Test script 100%, and no leaks under AddressSanitizer (26 leak reports before).

### Inversion counter (merge sort)

Folder: [`inversioncounter/`](inversioncounter/)

Counts inversions in O(n log n) and O(n^2).

- Reading input with no trailing newline looped forever (`char c` could not hold `EOF`).
- Your own `testinversion.sh` expected 5 inversions for `5 3 2 4 6 1`; the answer is 9 (the program was right). It also had a `{10000.. 1}` typo.

*Checked:* Both test scripts: 100%.

### Quickselect

Folder: [`quickselect/`](quickselect/)

k-th smallest element.

- The file began with stray characters (`, com/****...`) and did not compile.

*Checked:* Test script: 100%.

### Red-black tree

Folder: [`RBTree/`](RBTree/)

No changes were needed.

*Checked:* Test script: 100%.

### Sieve of Eratosthenes

Folder: [`sieve/`](sieve/)

No changes were needed.

*Checked:* Test script: 100%.

### Newton's method square root

Folder: [`sqrt/`](sqrt/)

No changes were needed.

*Checked:* Test script: 22/22.

### Stair climber (recursion)

Folder: [`stairclimber/`](stairclimber/)

No changes were needed.

*Checked:* Test script: 100%.

### Student records

Folder: [`student/`](student/)

No changes were needed.

*Checked:* Test script: 100%.

### Unique characters (bit vector)

Folder: [`unique/`](unique/)

No changes were needed.

*Checked:* Test script: 100%.

### Repository housekeeping

All test scripts were also re-run with AddressSanitizer and UndefinedBehaviorSanitizer; the only findings were the waterjug leaks above. Compiled binaries that had been committed were removed (the test scripts rebuild them) and are now ignored by git.
