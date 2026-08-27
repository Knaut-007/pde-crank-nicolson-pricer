# 04. Boundary Conditions and Greeks

## 1. Dirichlet Boundary Conditions
To solve the PDE, we must enforce boundary conditions at the edges of our spatial grid ($S = 0$ and $S = S_{max}$).

**For a European Call Option:**
*   **At $S = 0$:** The option is worthless. $V(0, t) = 0$.
*   **At $S = S_{max}$:** As $S \to \infty$, the probability of exercise approaches 1. The option value approaches the stock price minus the present value of the strike.
    $$V(S_{max}, t) \approx S_{max} - K e^{-r(T-t)}$$

## 2. American Early Exercise (Brennan-Schwartz)
For American options, the holder can exercise at any time. This creates a free-boundary problem where the option price must never fall below its intrinsic value. 
At each time step in the Crank-Nicolson solver, after solving the tridiagonal system, we enforce the condition:
$$V_j^{n} = \max(V_j^{n}, \text{Payoff}(S_j))$$

## 3. Computing Greeks via Finite Differences
Greeks are computed numerically from the final price surface using central difference approximations to ensure $O(\Delta S^2)$ accuracy.

**Delta ($\Delta$):** Rate of change of price with respect to the underlying.
$$\Delta = \frac{\partial V}{\partial S} \approx \frac{V_{j+1} - V_{j-1}}{2\Delta S}$$

**Gamma ($\Gamma$):** Rate of change of Delta.
$$\Gamma = \frac{\partial^2 V}{\partial S^2} \approx \frac{V_{j+1} - 2V_j + V_{j-1}}{\Delta S^2}$$

**Theta ($\Theta$):** Time decay (using forward difference in time to maturity, which acts as backward difference in actual time).
$$\Theta = \frac{\partial V}{\partial t} \approx \frac{V(t=\Delta t) - V(t=0)}{\Delta t}$$