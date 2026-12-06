# Sudoku

A generalized $N \times N$ Sudoku solver in C++ (`sudoku.cpp`) featuring explicit stack-based iterative backtracking and formatted ASCII subgrid I/O parsing and rendering.

---

## Implementation Details

- **Formatted Grid I/O (`readGrid` / `printGrid`):**
  - Automatically infers grid dimension $N$ from the first input row and sub-box size $m = \sqrt{N}$ (e.g., $9 \times 9$ with $3 \times 3$ boxes).
  - Strips `|` column dividers and `---+---` horizontal separator lines when parsing formatted puzzles like `sudoku.in` (using `.` for empty cells), and renders the solved grid with matching box borders.
  - Also includes `readSimple` / `printSimple` for raw space-separated grids.
- **Explicit Stack Backtracking (`solve`):**
  - Iterates across empty cells (`.`), testing candidate digits `'1'..'9'` against row, column, and $m \times m$ box constraints.
  - Pushes filled coordinates (`point{x, y}`) onto a `std::stack<point>` and pops back to the previous decision point on dead ends, reporting `"The input is not solvable."` if the stack empties.
  - Includes an experimental `solve2` scaffold sketching a 3D possibility matrix (`poss[i][j][digit]`) and priority queue.

---

## Sample Input (`sudoku.in`)

```text
. . . | . . . | . . .
. . . | 8 . 6 | . . .
. . . | 5 2 . | 3 . 1
------+-------+------
. 3 5 | . 8 . | 6 . .
. . 6 | 9 . . | 5 . .
. 4 . | . . 2 | . . .
------+-------+------
. . 8 | 2 1 . | 9 6 7
. . . | . . . | 8 . 2
. . 4 | . . . | 1 3 .
```

---

## Build & Run

```bash
g++ -O2 sudoku.cpp -o sudoku
./sudoku < sudoku.in
```
