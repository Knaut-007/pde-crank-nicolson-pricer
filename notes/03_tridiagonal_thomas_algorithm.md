# 03. Tridiagonal Matrix Algorithm (Thomas Algorithm)

## 1. System Formulation
The Crank-Nicolson implicit step requires solving a system of linear equations of the form:
$$A \cdot x = d$$
where $A$ is a tridiagonal matrix. For a grid with $M-1$ internal nodes, the system is:
$$a_i x_{i-1} + b_i x_i + c_i x_{i+1} = d_i \quad \text{for } i = 1, \dots, M-1$$

## 2. Algorithm Complexity
Standard Gaussian Elimination (LU Decomposition) for an $N \times N$ matrix requires $O(N^3)$ operations. Because our matrix is strictly tridiagonal, we use the Thomas Algorithm, which simplifies the decomposition and solves the system in $O(N)$ linear time without dynamic memory allocation. 

## 3. Forward Sweep
We eliminate the lower diagonal $a_i$ by modifying the main diagonal $b_i$ and the right-hand side $d_i$.
For the first row ($i=1$):
$$c'_1 = \frac{c_1}{b_1}$$
$$d'_1 = \frac{d_1}{b_1}$$

For the remaining rows ($i = 2, \dots, M-1$):
$$c'_i = \frac{c_i}{b_i - a_i c'_{i-1}}$$
$$d'_i = \frac{d_i - a_i d'_{i-1}}{b_i - a_i c'_{i-1}}$$

## 4. Back Substitution
With the lower diagonal eliminated, we solve for $x$ working backwards from the last row ($i = M-1$ down to $1$):
$$x_{M-1} = d'_{M-1}$$
$$x_i = d'_i - c'_i x_{i+1}$$