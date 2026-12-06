# Random Guess

Monte Carlo simulation in C++ (`random-guess.cpp`) comparing two guessing strategies on a 90-question, 5-option multiple-choice exam over `10,000` trials:
- Picking a single fixed option for every question (`single_number`).
- Picking a random option independently per question (`multiple_numbers`).

## Build & Run

```bash
g++ -O2 random-guess.cpp -o random-guess
./random-guess
```
