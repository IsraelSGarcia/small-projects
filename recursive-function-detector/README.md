# Recursive Function Detector

C++ static analysis tool (`recursive-checker.cpp`) that inspects student C submissions (`exercises/students/exercise-<N>/<student_id>/code.c`) to detect recursive function calls, using `evaluate-code/` and `evaluate-exercise/` helper scripts.

> **Requirement:** `bash` must be available in `PATH`.

## Build & Run

```bash
g++ -O2 recursive-checker.cpp -o recursive-checker
./recursive-checker <exercise_number> <student_number>
# Example:
./recursive-checker 1 2025000001
```
