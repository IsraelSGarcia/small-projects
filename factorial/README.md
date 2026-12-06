# Factorial

C++ factorial calculator (`factorial.cpp`) implementing two approaches:
- `longDoubleApproach`: fast computation up to `n = 1754` (`~1.98e+4930`).
- Custom arbitrary-precision `number` struct for factorials beyond `long double` limits.

See `factorial.help` for additional usage notes.

## Build & Run

```bash
g++ -O2 factorial.cpp -o factorial
./factorial
```
