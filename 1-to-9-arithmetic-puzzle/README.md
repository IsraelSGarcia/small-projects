# 1-to-9 Arithmetic Puzzle

Brute-force C++ solver for the classic 1-to-9 arithmetic digit puzzle:

```text
_ + _ - _ + 13 * _ / _ + 12 * _ + _ * _ / _ = 87
```

Each blank uses a distinct digit from `1` to `9` (testing permutations of `{1..9}`). Valid solutions are written to a timestamped file under `valids/` (`YYYYMMDDHHMMSS.txt`).

## Build & Run

```bash
g++ -O2 solver.cpp -o solver
./solver
```
