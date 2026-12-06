# Small Projects

A curated monorepo of standalone C++ and Python projects covering algorithms, numerical computation, arbitrary-precision arithmetic, static code analysis, Monte Carlo simulation, geometry, and demographic data analysis.

---

## Projects Index

| Project | Language | Overview |
|---|---|---|
| [`1-to-9-arithmetic-puzzle`](1-to-9-arithmetic-puzzle/) | C++ | Exhaustive permutation solver for the 9-digit arithmetic puzzle `_ + _ - _ + 13 * _ / _ + 12 * _ + _ * _ / _ = 87` with timestamped output logging. |
| [`base-changer`](base-changer/) | C++ | Numeral base converter transforming integers into string representations and digit vectors across bases `2` through `100`. |
| [`birth-and-fertility-rates`](birth-and-fertility-rates/) | Python | Web-scraped Wikipedia data parser, linear regression analyzer (`scipy.stats`), and 4-panel `matplotlib`/`seaborn` visualizer comparing birth rates vs. total fertility rates. |
| [`calculator`](calculator/) | C++ | Linked-list expression evaluator supporting arbitrary nested parentheses, `long double` precision, powers, factorials, logarithms of arbitrary base, percentages, and degree/radian trigonometry. |
| [`draw-tree`](draw-tree/) | C++ | Binary Search Tree (`ABP`) builder and horizontal ASCII tree renderer producing clean branch-aligned console diagrams. |
| [`factorial`](factorial/) | C++ | Benchmark and implementation of factorial computation via IEEE `long double` (up to $n = 1754$) and a custom base-256 arbitrary-precision big-integer `number` struct (tested up to $118{,}000!$). |
| [`minecraft-triangulation`](minecraft-triangulation/) | C++ | Stronghold coordinate locator computing the 2D intersection of two Eye of Ender bearing rays $(X, Z, \theta)$. |
| [`random-guess`](random-guess/) | C++ | 10,000-trial Monte Carlo simulation comparing single-letter guessing vs. independent random guessing on a 90-question, 5-choice exam. |
| [`recursive-function-detector`](recursive-function-detector/) | C++ | Automated grading & static analysis pipeline that verifies student C/C++ output via `diff` and parses function AST-like scopes to detect direct recursion. |
| [`sudoku`](sudoku/) | C++ | Generalized $N \times N$ Sudoku solver using explicit stack-based backtracking with formatted subgrid (`|`, `---+---`) I/O parsing and rendering. |

---

## Requirements

- **C++ Projects:** A C++17 (or newer) compiler such as `g++` (GCC/MinGW). Note: `recursive-function-detector` additionally requires `bash` in `PATH`.
- **Python Project (`birth-and-fertility-rates`):** Python 3.10+ with `beautifulsoup4`, `pandas`, `numpy`, `scipy`, `matplotlib`, and `seaborn`.

Each subproject folder contains its own dedicated `README.md` detailing the exact mathematical formulation, implementation mechanics, input/output schemas, and build/run instructions.
