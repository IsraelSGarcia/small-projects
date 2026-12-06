# Calculator

A doubly-linked-list (`std::list<symbol>`) scientific expression evaluator in C++ (`calculator.cpp`) supporting arbitrarily nested parentheses, `long double` precision arithmetic, custom-base logarithms, factorials, percentages, mathematical constants, and automatic **degree (`deg`) / radian (`rad`)** unit tracking.

---

## Architecture & Evaluation Pipeline

1. **Tokenization:** Strips whitespace and parses numeric literals, identifiers (`pi`, `e`, `sin`, `log2`, `log<B>`, `deg`, `rad`, etc.), and operator symbols into a `std::list<symbol>`, wrapping the entire expression in implicit outer `(` ... `)`.
2. **Parenthesis Resolution:** Pairs opening/closing parentheses via a `std::stack` and sorts sub-expressions from **innermost to outermost** by span length (`end->id - start->id`), evaluating each slice sequentially inside `evaluate()`.
3. **Operator Precedence Within Each Scope:**
   - **Pass 1 (Functions & Unary/Postfix):** `^` (power), `!` (factorial), `exp` ($e^x$), `%` (percentage or `%` of next operand), `log` / `log10`, `log2`, arbitrary-base `log<N>` (e.g., `log5(25)` via $\log_2(x)/\log_2(N)$), `ln`, `sqrt`, `sin`, `cos`, `tan`, `arcsin`, `arccos`, `arctan`, `deg`, and `rad`.
   - **Pass 2:** Multiplication (`*`) and division (`/`).
   - **Pass 3:** Addition (`+`), binary subtraction (`-`), and unary signs (`+x`, `-x`).
4. **Scientific Formatting:** Uses `std::numeric_limits<long double>::digits10 - 3` significant digits, strips trailing fractional zeros on `e-` notation, formats `e+` exponents as ` * 10^k`, and appends `deg` or `rad` tags for inverse-trig and angle-conversion outputs.

---

## Project Structure

```text
calculator/
├── calculator.cpp   # Tokenizer, nested parenthesis solver, and scientific formatter
├── calculator.in    # Sample input file (high-precision floating-point test cases)
└── calculator.help  # Quick compile & run command reference
```

---

## Build & Run

```bash
g++ -O2 calculator.cpp -o calculator
./calculator < calculator.in
```
