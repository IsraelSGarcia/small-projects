# Birth and Fertility Rates

A Python demographic analysis and visualization script (`compare_rates.py`) that parses locally saved Wikipedia tables for country **crude birth rates** (births per 1,000 population) and **total fertility rates** (children per woman), performs statistical summary and ordinary least-squares (OLS) linear regression via `scipy.stats`, and outputs a high-resolution 4-panel diagnostic figure (`birth_fertility_comparison.png`).

---

## Methodology & Data Pipeline

1. **HTML Extraction (`BeautifulSoup`):**
   - `extract_birth_rates('List of countries by birth rate - Wikipedia.html')`: Parses the `wikitable`, preferring CIA World Factbook 2023 values (column 3) and falling back to PRB 2022 values (column 2) when missing.
   - `extract_fertility_rates('List of countries by total fertility rate - Wikipedia.html')`: Parses the primary UN 2025 `wikitable` (`tables[0]`).
2. **Dataset Alignment (`pandas`):** Inner-joins both tables on `Country`.
3. **Statistical & Linearity Analysis (`scipy.stats.linregress`):**
   - Computes descriptive statistics (mean, median, min/max with country labels) for both distributions.
   - Fits $\text{Birth Rate} = m \cdot \text{Fertility Rate} + b$ and reports Pearson $r$, $R^2$, $p$-value, standard error, and variance explained.
4. **4-Panel Visualization (`matplotlib` + `seaborn`, 300 DPI):**
   - **Panel 1:** Scatter plot (colored by birth rate with `viridis` colormap) overlaid with the OLS regression line and $R^2$.
   - **Panel 2:** Horizontal bar chart of the **Top 20 Countries by Birth Rate**.
   - **Panel 3:** Horizontal bar chart of the **Top 20 Countries by Fertility Rate**.
   - **Panel 4:** Grouped side-by-side comparison across diverse reference countries (e.g., Niger, Mali, Chad, India, Brazil, United States, China, Japan, South Korea, Italy, Spain, Germany), scaling Fertility Rate by $\times 10$ for direct visual alignment.

---

## Project Structure

```text
birth-and-fertility-rates/
├── compare_rates.py                                          # Main parser, statistical analyzer, and plotter
├── birth_fertility_comparison.png                            # Generated 4-panel chart (300 DPI)
├── List of countries by birth rate - Wikipedia.html          # Saved Wikipedia birth rate dataset
├── List of countries by total fertility rate - Wikipedia.html# Saved Wikipedia total fertility rate dataset
└── *_files/                                                  # Saved page assets
```

---

## Dependencies & Execution

```bash
pip install beautifulsoup4 pandas numpy scipy matplotlib seaborn
python compare_rates.py
```
