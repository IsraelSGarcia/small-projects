# Random Guess

A C++ Monte Carlo simulation (`random-guess.cpp`) evaluating whether picking one fixed letter for every question outperforms guessing randomly on each question independently in a **90-question, 5-choice multiple-choice exam** (such as the Brazilian ENEM).

---

## Simulation Design

Across $T = 10{,}000$ independent exam trials (`std::mt19937` seeded via `std::random_device`, uniform integer distribution over $\{1, 2, 3, 4, 5\}$):

1. Generates a random 90-question answer key `answers[0..89]`.
2. **Fixed Single-Option Strategy (`single_number`):** Picks one random option $c \in \{1..5\}$ and applies it to all 90 questions.
3. **Per-Question Random Strategy (`multiple_numbers`):** Picks an independent random option for each of the 90 questions.
4. Tracks cumulative hit rates (`hits / ((i + 1) * 90)`) per iteration and reports the final empirical accuracy of both strategies alongside `count` (number of trials where `single_number > multiple_numbers`).

*(Analytically, both strategies have identical expected hit rate $E[\text{accuracy}] = 1/5 = 0.20$, while the fixed-choice strategy exhibits higher variance when answer keys deviate from exact uniformity or lower variance when balanced.)*

---

## Build & Run

```bash
g++ -O2 random-guess.cpp -o random-guess
./random-guess
```
