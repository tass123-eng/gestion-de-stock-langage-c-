Eya
Eya Sahli
import matplotlib.pyplot as plt
import numpy as np
import math

# Given data
E_R_A = 7  # Expected return of A in percentage
E_R_B = 4  # Expected return of B in percentage
sigma_A = 10  # Standard deviation of A in percentage
sigma_B = 5   # Standard deviation of B in percentage
rho_AB = 0.5  # Correlation between A and B

# Function to calculate portfolio's expected return
def expected_return(w_A, E_R_A, E_R_B):
    return w_A * E_R_A + (1 - w_A) * E_R_B

# Function to calculate portfolio's standard deviation
def portfolio_std(w_A, sigma_A, sigma_B, rho_AB):
    return math.sqrt(
        (w_A**2 * sigma_A**2) + 
        ((1 - w_A)**2 * sigma_B**2) + 
        (2 * w_A * (1 - w_A) * sigma_A * sigma_B * rho_AB)
    )

# Range of weights for portfolio A (from 0% to 100%)
weights_A = np.linspace(0, 1, 100)

# Calculate expected returns and standard deviations for the portfolios
E_R_P = expected_return(weights_A, E_R_A, E_R_B)
sigma_P = portfolio_std(weights_A, sigma_A, sigma_B, rho_AB)

# Plot the efficient frontier (accessible portfolios)
plt.figure(figsize=(8, 6))
plt.plot(sigma_P, E_R_P, label="Frontière des portefeuilles accessibles", color="blue", lw=2)

# Mark the individual portfolios
portfolios = {
    1: {"weight_A": 1.00, "E_R_P": 7, "sigma_P": 10},
    2: {"weight_A": 0.90, "E_R_P": 6.70, "sigma_P": 9.01},
    3: {"weight_A": 0.80, "E_R_P": 6.40, "sigma_P": 8.54},
    4: {"weight_A": 0.70, "E_R_P": 6.10, "sigma_P": 7.16},
    5: {"weight_A": 0.60, "E_R_P": 5.80, "sigma_P": 7.21},
    6: {"weight_A": 0.50, "E_R_P": 5.50, "sigma_P": 5.59},
    7: {"weight_A": 0.40, "E_R_P": 5.20, "sigma_P": 6.08},
    8: {"weight_A": 0.30, "E_R_P": 4.90, "sigma_P": 4.61},
    9: {"weight_A": 0.20, "E_R_P": 4.60, "sigma_P": 4.47},
    10: {"weight_A": 0.10, "E_R_P": 4.30, "sigma_P": 4.61},
    11: {"weight_A": 0.00, "E_R_P": 4.00, "sigma_P": 5.00},
}

# Plot individual points for each portfolio
for portfolio in portfolios.values():
    plt.scatter(portfolio["sigma_P"], portfolio["E_R_P"], color="red", zorder=5)

# Labels and title
plt.title("Portefeuilles accessibles : Frontière des portefeuilles combinés", fontsize=14)
plt.xlabel("Risque (Écart type, %)", fontsize=12)
plt.ylabel("Rendement attendu (%)", fontsize=12)

# Show the plot
plt.grid(True)
plt.legend()
plt.show()