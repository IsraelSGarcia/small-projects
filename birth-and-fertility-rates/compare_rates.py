import re
from bs4 import BeautifulSoup
import pandas as pd
import numpy as np
from scipy import stats
import matplotlib
matplotlib.use('Agg')  # Use non-interactive backend
import matplotlib.pyplot as plt
import seaborn as sns

# Set style for better-looking plots
sns.set_style("whitegrid")
plt.rcParams['figure.figsize'] = (14, 8)

def extract_birth_rates(html_file):
    """Extract birth rate data from HTML file"""
    with open(html_file, 'r', encoding='utf-8') as f:
        content = f.read()
    
    soup = BeautifulSoup(content, 'html.parser')
    table = soup.find('table', class_='wikitable')
    
    countries = []
    birth_rates = []
    
    if table:
        rows = table.find_all('tr')[1:]  # Skip header row
        for row in rows:
            cells = row.find_all('td')
            if len(cells) >= 3:
                # Extract country name (remove flag icons and links)
                country_cell = cells[0]
                country_link = country_cell.find('a')
                if country_link:
                    country = country_link.get_text(strip=True)
                else:
                    country = country_cell.get_text(strip=True)
                
                # Get birth rate from second column (PRB 2022) or third column (CIA WF 2023)
                # Try CIA WF 2023 first (more recent), fall back to PRB 2022
                birth_rate_str = None
                if len(cells) >= 3:
                    birth_rate_str = cells[2].get_text(strip=True)
                    if not birth_rate_str or birth_rate_str == '-':
                        birth_rate_str = cells[1].get_text(strip=True)
                
                if birth_rate_str and birth_rate_str != '-':
                    try:
                        birth_rate = float(birth_rate_str)
                        countries.append(country)
                        birth_rates.append(birth_rate)
                    except ValueError:
                        continue
    
    return pd.DataFrame({'Country': countries, 'Birth_Rate': birth_rates})

def extract_fertility_rates(html_file):
    """Extract fertility rate data from HTML file"""
    with open(html_file, 'r', encoding='utf-8') as f:
        content = f.read()
    
    soup = BeautifulSoup(content, 'html.parser')
    # Find the first wikitable (UN 2025 list)
    tables = soup.find_all('table', class_='wikitable')
    
    countries = []
    fertility_rates = []
    
    # Use the first table (UN 2025 list)
    if tables:
        table = tables[0]
        rows = table.find_all('tr')[1:]  # Skip header row
        for row in rows:
            cells = row.find_all('td')
            if len(cells) >= 3:
                # Extract country name (second column, index 1)
                country_cell = cells[1]
                country_link = country_cell.find('a')
                if country_link:
                    country = country_link.get_text(strip=True)
                else:
                    country = country_cell.get_text(strip=True)
                
                # Get fertility rate (third column, index 2)
                fertility_rate_str = cells[2].get_text(strip=True)
                
                if fertility_rate_str and fertility_rate_str != '-':
                    try:
                        fertility_rate = float(fertility_rate_str)
                        countries.append(country)
                        fertility_rates.append(fertility_rate)
                    except ValueError:
                        continue
    
    return pd.DataFrame({'Country': countries, 'Fertility_Rate': fertility_rates})

# Extract data from both HTML files
print("Extracting birth rate data...")
birth_df = extract_birth_rates('List of countries by birth rate - Wikipedia.html')

print("Extracting fertility rate data...")
fertility_df = extract_fertility_rates('List of countries by total fertility rate - Wikipedia.html')

# Merge the dataframes on country name
print("Merging data...")
merged_df = pd.merge(birth_df, fertility_df, on='Country', how='inner')

print(f"Found {len(merged_df)} countries with both rates")

# Create comparison graph
fig, axes = plt.subplots(2, 2, figsize=(16, 12))
fig.suptitle('Comparison of Birth Rates and Fertility Rates by Country', fontsize=16, fontweight='bold')

# 1. Scatter plot: Birth Rate vs Fertility Rate with linear regression
ax1 = axes[0, 0]
scatter = ax1.scatter(merged_df['Fertility_Rate'], merged_df['Birth_Rate'], 
                     alpha=0.6, s=50, c=merged_df['Birth_Rate'], cmap='viridis')

# Calculate linear regression
x = merged_df['Fertility_Rate'].values
y = merged_df['Birth_Rate'].values
slope, intercept, r_value, p_value, std_err = stats.linregress(x, y)
r_squared = r_value ** 2

# Create regression line
x_line = np.linspace(x.min(), x.max(), 100)
y_line = slope * x_line + intercept

# Plot regression line
ax1.plot(x_line, y_line, 'r--', linewidth=2, label=f'Linear fit (R² = {r_squared:.3f})')
ax1.legend()

ax1.set_xlabel('Total Fertility Rate (children per woman)', fontsize=11)
ax1.set_ylabel('Birth Rate (per 1,000 population)', fontsize=11)
ax1.set_title('Birth Rate vs Fertility Rate', fontsize=12, fontweight='bold')
ax1.grid(True, alpha=0.3)
plt.colorbar(scatter, ax=ax1, label='Birth Rate')

# 2. Top 20 countries by birth rate
ax2 = axes[0, 1]
top_birth = merged_df.nlargest(20, 'Birth_Rate')
ax2.barh(range(len(top_birth)), top_birth['Birth_Rate'], color='steelblue', alpha=0.7)
ax2.set_yticks(range(len(top_birth)))
ax2.set_yticklabels(top_birth['Country'], fontsize=8)
ax2.set_xlabel('Birth Rate (per 1,000 population)', fontsize=11)
ax2.set_title('Top 20 Countries by Birth Rate', fontsize=12, fontweight='bold')
ax2.invert_yaxis()
ax2.grid(True, alpha=0.3, axis='x')

# 3. Top 20 countries by fertility rate
ax3 = axes[1, 0]
top_fertility = merged_df.nlargest(20, 'Fertility_Rate')
ax3.barh(range(len(top_fertility)), top_fertility['Fertility_Rate'], color='coral', alpha=0.7)
ax3.set_yticks(range(len(top_fertility)))
ax3.set_yticklabels(top_fertility['Country'], fontsize=8)
ax3.set_xlabel('Fertility Rate (children per woman)', fontsize=11)
ax3.set_title('Top 20 Countries by Fertility Rate', fontsize=12, fontweight='bold')
ax3.invert_yaxis()
ax3.grid(True, alpha=0.3, axis='x')

# 4. Side-by-side comparison for selected countries
ax4 = axes[1, 1]
# Select diverse countries (high, medium, low rates)
selected_countries = ['Niger', 'Mali', 'Chad', 'Somalia', 'Afghanistan', 
                     'India', 'Brazil', 'United States', 'China', 'Japan',
                     'South Korea', 'Italy', 'Spain', 'Germany']
available_countries = [c for c in selected_countries if c in merged_df['Country'].values]
if len(available_countries) < 5:
    # If not enough selected countries, use top and bottom countries
    available_countries = list(merged_df.nlargest(5, 'Birth_Rate')['Country']) + \
                        list(merged_df.nsmallest(5, 'Birth_Rate')['Country'])
    available_countries = list(dict.fromkeys(available_countries))[:10]

comparison_df = merged_df[merged_df['Country'].isin(available_countries)].sort_values('Birth_Rate', ascending=False)

x = range(len(comparison_df))
width = 0.35
ax4.bar([i - width/2 for i in x], comparison_df['Birth_Rate'], width, 
        label='Birth Rate (per 1,000)', color='steelblue', alpha=0.7)
ax4.bar([i + width/2 for i in x], comparison_df['Fertility_Rate'] * 10, width, 
        label='Fertility Rate (×10)', color='coral', alpha=0.7)
ax4.set_xticks(x)
ax4.set_xticklabels(comparison_df['Country'], rotation=45, ha='right', fontsize=8)
ax4.set_ylabel('Rate', fontsize=11)
ax4.set_title('Selected Countries: Birth Rate vs Fertility Rate', fontsize=12, fontweight='bold')
ax4.legend()
ax4.grid(True, alpha=0.3, axis='y')

plt.tight_layout()
plt.savefig('birth_fertility_comparison.png', dpi=300, bbox_inches='tight')
plt.close()  # Close the figure to free memory
print("\nGraph saved as 'birth_fertility_comparison.png'")

# Print some statistics
print("\n=== Statistics ===")
print(f"Total countries analyzed: {len(merged_df)}")
print(f"\nBirth Rate Statistics:")
print(f"  Mean: {merged_df['Birth_Rate'].mean():.2f} per 1,000")
print(f"  Median: {merged_df['Birth_Rate'].median():.2f} per 1,000")
print(f"  Min: {merged_df['Birth_Rate'].min():.2f} per 1,000 ({merged_df.loc[merged_df['Birth_Rate'].idxmin(), 'Country']})")
print(f"  Max: {merged_df['Birth_Rate'].max():.2f} per 1,000 ({merged_df.loc[merged_df['Birth_Rate'].idxmax(), 'Country']})")
print(f"\nFertility Rate Statistics:")
print(f"  Mean: {merged_df['Fertility_Rate'].mean():.2f} children per woman")
print(f"  Median: {merged_df['Fertility_Rate'].median():.2f} children per woman")
print(f"  Min: {merged_df['Fertility_Rate'].min():.2f} ({merged_df.loc[merged_df['Fertility_Rate'].idxmin(), 'Country']})")
print(f"  Max: {merged_df['Fertility_Rate'].max():.2f} ({merged_df.loc[merged_df['Fertility_Rate'].idxmax(), 'Country']})")

# Print linearity analysis
print(f"\n=== Linearity Analysis ===")
print(f"Pearson Correlation Coefficient (r): {r_value:.4f}")
print(f"R-squared (R²): {r_squared:.4f}")
print(f"Linear Regression Equation: Birth Rate = {slope:.2f} × Fertility Rate + {intercept:.2f}")
print(f"P-value: {p_value:.2e}")
print(f"Standard Error: {std_err:.4f}")

# Interpretation
if r_squared > 0.9:
    linearity = "Very strong linear relationship"
elif r_squared > 0.7:
    linearity = "Strong linear relationship"
elif r_squared > 0.5:
    linearity = "Moderate linear relationship"
elif r_squared > 0.3:
    linearity = "Weak linear relationship"
else:
    linearity = "Very weak or no linear relationship"

print(f"\nInterpretation: {linearity}")
print(f"  ({r_squared*100:.1f}% of the variance in Birth Rate can be explained by Fertility Rate)")
