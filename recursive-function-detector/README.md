# Recursive Function Detector

A C++ automated grading and static source-code analysis tool (`recursive-checker.cpp`) that evaluates student C/C++ programming submissions in two stages: first validating functional correctness via output `diff`, and then parsing function scopes to verify that the solution uses **direct recursion**.

> **Platform Requirement:** `bash` must be available in `PATH` (invoked via `system("bash -c ...")`).

---

## Verification Pipeline

When invoked as `./recursive-checker <exercise_number> <student_number>`:

1. **Functional Output Verification (`evaluate-exercise/`):**
   - Compiles and runs `evaluate-exercise/evaluate-exercise.cpp` (delegating to `evaluate-code/`) against `exercises/expected/exercise-<N>/` (`input.txt`, `output.txt`).
   - Only proceeds to static recursion checking if the output matches `"Valid by diff.\n"`.
2. **Comment Stripping:**
   - Opens `exercises/students/exercise-<N>/<student_number>/code.c` (falling back to `code.cpp`).
   - Strips all single-line (`// ...`) and multi-line (`/* ... */`) comments to prevent false positives inside commented code.
3. **Scope-Aware Function Parsing:**
   - Scans for function definitions `<name>(...) { ... }`, ignoring C/C++ control-flow keywords (`if`, `while`, `for`, `switch`, `catch`).
   - Balances nested parentheses `(...)` and curly braces `{...}` using stacks to isolate each function's exact body span.
   - Searches inside the body (`function_find`) for a call `<name>(...)` (verifying `(` follows optional whitespace after `<name>`).
   - Outputs `"Valid by recursive-checker."` if any function calls itself, or `"Invalid by recursive-checker."` otherwise.

---

## Project Structure

```text
recursive-function-detector/
├── recursive-checker.cpp               # Main pipeline orchestrator & static recursion detector
├── evaluate-exercise/
│   └── evaluate-exercise.cpp           # Exercise-level diff harness
├── evaluate-code/
│   └── evaluate-code.cpp               # Student code compilation & execution runner
└── exercises/
    ├── expected/exercise-<N>/          # Reference input.txt, output.txt, source.c
    └── students/exercise-<N>/<id>/     # Student submissions (code.c / code.cpp)
```

---

## Build & Run

```bash
g++ -O2 recursive-checker.cpp -o recursive-checker
./recursive-checker <exercise_number> <student_number>

# Example:
./recursive-checker 1 2025000001
```
