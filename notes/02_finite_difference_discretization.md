# 02. Finite Difference Discretization

## 1. Space-Time Grid
We discretize the continuous space-time domain into a grid:
$$S_j = j\Delta S$$
$$t_n = n\Delta t$$
Let $V_j^n$ denote the option price at spatial node $j$ and time step $n$.

## 2. Finite Difference Approximations
Using Taylor series expansion, we approximate the partial derivatives:

**Time Derivative (Forward Difference):**
$$\frac{\partial V}{\partial t} \approx \frac{V_j^{n+1} - V_j^n}{\Delta t}$$

**Spatial First Derivative (Central Difference):**
$$\frac{\partial V}{\partial S} \approx \frac{V_{j+1}^n - V_{j-1}^n}{2\Delta S}$$

**Spatial Second Derivative (Central Difference):**
$$\frac{\partial^2 V}{\partial S^2} \approx \frac{V_{j+1}^n - 2V_j^n + V_{j-1}^n}{\Delta S^2}$$

## 3. The Crank-Nicolson Scheme
The Crank-Nicolson method averages the implicit scheme (evaluated at $n+1$) and the explicit scheme (evaluated at $n$). This yields a scheme that is second-order accurate in both space and time $O(\Delta t^2 + \Delta S^2)$.

Substituting the finite differences into the Black-Scholes PDE and taking the average across time steps yields:
$$\frac{V_j^{n+1} - V_j^n}{\Delta t} + \frac{1}{2}\left(L_{BS}V^{n+1} + L_{BS}V^n\right) = 0$$
where $L_{BS}$ is the spatial differential operator.

Rearranging terms to isolate the unknown time step $n+1$ on the left side gives a tridiagonal system:
$$-\alpha_j V_{j-1}^{n+1} + (1 - \beta_j)V_j^{n+1} - \gamma_j V_{j+1}^{n+1} = \alpha_j V_{j-1}^n + (1 + \beta_j)V_j^n + \gamma_j V_{j+1}^n$$
Where the pre-computed coefficients in our C++ loop are:
$$\alpha_j = \frac{1}{4}\Delta t(\sigma^2 j^2 - rj)$$
$$\beta_j = -\frac{1}{2}\Delta t(\sigma^2 j^2 + r)$$
$$\gamma_j = \frac{1}{4}\Delta t(\sigma^2 j^2 + rj)$$

## 4. Stability Analysis
Through Von Neumann stability analysis, the amplification factor $G$ for the Crank-Nicolson scheme is:
$$G = \frac{1 - \text{Explicit Terms}}{1 + \text{Implicit Terms}}$$
Because $|G| \leq 1$ for all positive parameter choices, the scheme is **unconditionally stable**, preventing floating-point explosion regardless of the choice of $\Delta t$ and $\Delta S$.