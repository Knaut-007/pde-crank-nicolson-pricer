# 📈 Crank-Nicolson PDE Option Pricer & Greeks Engine

A production-grade C++ implementation of a Finite-Difference Crank-Nicolson solver for the 1D Black-Scholes Partial Differential Equation (PDE). This numerical engine prices European and American options, computes first and second-order risk sensitivities (Greeks), and benchmarks numerical outputs against exact analytical closed-form solutions.

## 🚀 Core Architecture & Features

*   **Numerical Scheme:** Unconditionally stable, second-order accurate $O(\Delta t^2 + \Delta S^2)$ Crank-Nicolson finite difference grid.
*   **Linear Algebra Engine:** Custom Thomas Algorithm (Tridiagonal Matrix Algorithm) solver executing in $O(N)$ linear time.
*   **Memory Optimization:** Zero dynamic memory allocation (`new` or `std::vector::resize`) inside the high-frequency backward time-stepping hot loop.
*   **Early Exercise:** Brennan-Schwartz projection logic to enforce American option free-boundary constraints $V(S, t) \ge \max(S - K, 0)$.
*   **Risk Analytics:** Central finite difference continuous space-time approximations for $\Delta$ (Delta), $\Gamma$ (Gamma), and $\Theta$ (Theta).
*   **Strict Modern C++:** Object-oriented payoff interfaces, zero-initialized POD grids, and compiled with rigorous static analysis flags (`-Wall -Wextra -Wpedantic -Wconversion`).

## 📁 Repository Structure

```text
pde-crank-nicolson-pricer/
├── CMakeLists.txt              # Build configuration enforcing strict compiler flags
├── include/                    # Header files (Interfaces, Grid structs, Solver classes)
├── src/                        # Implementation files and main entry point
├── tests/                      # Automated numerical convergence test suite
└── notes/                      # Mathematical derivations and quant interview Q&A
```

## 📐 Mathematical Documentation

This repository includes a dedicated `notes/` directory containing complete mathematical proofs and theoretical derivations detailing the engine's design:

1.  [`01_pde_derivation.md`](notes/01_pde_derivation.md): Ito's Lemma, Delta-hedging, and the Black-Scholes derivation.
2.  [`02_finite_difference_discretization.md`](notes/02_finite_difference_discretization.md): Crank-Nicolson stencil formulation and Von Neumann stability.
3.  [`03_tridiagonal_thomas_algorithm.md`](notes/03_tridiagonal_thomas_algorithm.md): $O(N)$ LU decomposition for tridiagonal systems.
4.  [`04_boundary_conditions_and_greeks.md`](notes/04_boundary_conditions_and_greeks.md): Dirichlet boundaries, early exercise, and numerical Greeks.
5.  [`05_interview_qa.md`](notes/05_interview_qa.md): High-yield Quant Dev / Quant Research interview concepts (e.g., Rannacher Smoothing).

## 🛠️ Build & Execution Instructions

This project utilizes `CMake` for cross-platform, out-of-source builds.

**1. Generate Makefiles & Build**
```powershell
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
cmake --build .
```

**2. Run the Pricing Application**
```powershell
.\PricerApp.exe
```
*Expected Output:* Side-by-side comparison of Exact Black-Scholes vs. Numerical Crank-Nicolson prices, Delta, Gamma, and Theta.

**3. Run the Convergence Test Suite**
```powershell
.\RunTests.exe
```
*Expected Output:* Automated execution of edge-case pricing tests (Deep ITM/OTM, High-Gamma Short Maturity) utilizing continuous sub-grid linear interpolation to verify strict error tolerances ($< 0.05\%$).