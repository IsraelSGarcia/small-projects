# 1-to-9 Arithmetic Puzzle

An exhaustive permutation solver in C++ (`solver.cpp`) for the classic Vietnamese/9-digit arithmetic puzzle:

$$x_0 + x_1 - x_2 + \frac{13 \cdot x_3}{x_4} + 12 \cdot x_5 + \frac{x_6 \cdot x_7}{x_8} = 87$$

where $(x_0, x_1, \dots, x_8)$ is a permutation of $\{1, 2, 3, 4, 5, 6, 7, 8, 9\}$ without repetition.

---

## Implementation Details

- **Floating-Point Exactness:** Elements are stored in `double numbers[] = {1, 2, 3, 4, 5, 6, 7, 8, 9}` so divisions (`13 * x_3 / x_4` and `x_6 * x_7 / x_8`) evaluate with fractional precision rather than truncating integer division.
- **Permutation Search:** Iterates using `std::next_permutation` and evaluates the target equality against `87`.
- **Timestamped Persistence:** Formats the local system timestamp as `YYYYMMDDHHMMSS` (`%Y%m%d%H%M%S`) and writes all valid 9-digit solutions (one space-separated permutation per line) into `valids/<timestamp>.txt`.

---

## Project Structure

```text
1-to-9-arithmetic-puzzle/
├── solver.cpp   # Permutation solver and timestamped file writer
└── valids/      # Output directory storing generated solution logs
```

---

## Build & Run

Ensure the `valids/` directory exists before running:

```bash
g++ -O2 solver.cpp -o solver
./solver
```
