# Base Changer

A C++ CLI utility (`baseChanger.cpp`) that reads base-10 integers from `stdin` and outputs their representation across **every numeral base from `2` to `100`**.

---

## Implementation Details

The source implements two complementary conversion routines:

1. **`changeBaseToVector(int number, int base)`:**
   - Repeatedly extracts remainders `number % base` and reverses the resulting digit sequence to return a `std::vector<int>` in most-significant-digit-first order.
   - Supports arbitrarily large bases (up to `100` in `main()`, and beyond) without running out of alphanumeric ASCII characters.
2. **`changeBaseToString(int number, int base)`:**
   - Encodes remainders `0–9` as `'0'–'9'` and `10–35` as `'A'–'Z'`, returning a compact `std::string` representation for standard bases up to base `36`.

---

## Build & Run

```bash
g++ -O2 baseChanger.cpp -o baseChanger
./baseChanger
```

### Example Interaction

Input (`stdin`):
```text
42
```

Output (`stdout`, showing base `b: d_k ... d_0` for $b \in [2, 100]$):
```text
2: 1 0 1 0 1 0
3: 1 1 2 0
...
16: 2 10
...
42: 1 0
...
100: 42
```
