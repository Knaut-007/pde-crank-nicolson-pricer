# 05. Quant Interview Q&A: Numerical Methods

**Q: Why use Crank-Nicolson instead of Explicit Euler for pricing PDEs?**
**A:** The Explicit Euler method is conditionally stable; it requires $\Delta t \leq \frac{\Delta S^2}{\sigma^2 S^2}$, meaning doubling the spatial resolution requires heavily restricting the time steps, making it computationally expensive. Crank-Nicolson is unconditionally stable (proven via Von Neumann stability analysis) and provides higher accuracy ($O(\Delta t^2 + \Delta S^2)$ compared to explicit's $O(\Delta t + \Delta S^2)$).

**Q: What is the time and space complexity of your solver?**
**A:** For a grid with $M$ spatial steps and $N$ time steps, the space complexity is $O(M)$ because we only need to store the current and previous time step vectors, plus the pre-allocated Thomas algorithm workspaces. The time complexity is $O(M \times N)$ because the Thomas algorithm solves the tridiagonal system in $O(M)$ linear operations at each of the $N$ time steps.

**Q: Crank-Nicolson is unconditionally stable, but it can sometimes produce oscillations around the strike price. Why?**
**A:** The payoff function of an option has a discontinuous first derivative at the strike price (a "kink"). Crank-Nicolson averages the explicit and implicit steps, and does not dampen high-frequency error modes as effectively as fully implicit schemes. This can cause spurious oscillations in the Greeks (especially Gamma) near the strike.

**Q: How do you fix these oscillations in production?**
**A:** The standard industry fix is **Rannacher Smoothing**. You take the first few time steps (usually 2 to 4) immediately backward from maturity using a fully Implicit Euler scheme, which heavily dampens high-frequency noise from the payoff kink. You then switch to Crank-Nicolson for the remainder of the grid to regain second-order accuracy.