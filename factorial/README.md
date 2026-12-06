# Factorial

A C++ implementation and benchmark (`factorial.cpp`) comparing standard IEEE `long double` factorial computation against a **custom base-256 arbitrary-precision big-integer (`number`) struct** built from scratch.

---

## Implemented Approaches

### 1. IEEE Extended Precision (`longDoubleApproach`)
- Computes $n!$ iteratively in `long double` up to the overflow ceiling at **$n = 1754$** ($\approx 1.98 \times 10^{4930}$), logging each step in scientific notation (`longDouble.out`).

### 2. Custom Base-256 Arbitrary-Precision Big Integer (`struct number`)
- Stores magnitude as a big-endian byte string (`std::basic_string<unsigned char> rep`) in base $256$, paired with an `isNegative` sign flag.
- **Arithmetic Operators:**
  - `operator+`: Handles same-sign carry addition and opposite-sign magnitude comparison with borrow subtraction.
  - `operator*`: Grade-school $O(\text{len}_1 \cdot \text{len}_2)$ byte-wise multiplication with base-256 carry propagation and leading-zero stripping.
- **Formatting:**
  - `to_string()`: Repeated base-256 $\to$ base-10 conversion to exact decimal digits.
  - `to_scientific_string(int precision)`: Formats arbitrary-size results in scientific notation (`1.83e+547238`).
- **Benchmark Note (from source):** Computed up to **$118{,}000!$** ($\approx 1.83 \times 10^{547238}$, occupying `227,236` bytes in `rep`), recorded in `arbritarilyLargeNumber.out`.

---

## Project Structure

```text
factorial/
├── factorial.cpp                # longDoubleApproach and custom base-256 big-integer engine
├── factorial.help               # Compile & benchmark execution snippet
├── longDouble.out               # Output log for longDoubleApproach
└── arbritarilyLargeNumber.out   # Output log for arbitrary-precision run
```

---

## Build & Run

```bash
g++ -O2 factorial.cpp -o factorial
./factorial
```
