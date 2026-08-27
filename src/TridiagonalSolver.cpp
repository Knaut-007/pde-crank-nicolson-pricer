#include "TridiagonalSolver.hpp"
#include <stdexcept>

TridiagonalSolver::TridiagonalSolver(std::size_t size) 
    : c_prime(size, 0.0), d_prime(size, 0.0) {}

void TridiagonalSolver::solve(const std::vector<double>& a,
                              const std::vector<double>& b,
                              const std::vector<double>& c,
                              const std::vector<double>& d,
                              std::vector<double>& x) {
    
    const std::size_t n = b.size();
    
    if (n == 0) return;
    
    // Bounds checking for safety. In a hyper-optimized production environment, 
    // you might wrap this in an #ifndef NDEBUG block.
    if (a.size() != n || c.size() != n || d.size() != n || x.size() != n) {
        throw std::invalid_argument("TridiagonalSolver: All input vectors must have the same size.");
    }
    if (c_prime.size() < n || d_prime.size() < n) {
        throw std::invalid_argument("TridiagonalSolver: Workspace size is smaller than system size.");
    }

    // --- Step 1: Forward Sweep ---
    c_prime[0] = c[0] / b[0];
    d_prime[0] = d[0] / b[0];

    for (std::size_t i = 1; i < n; ++i) {
        double denominator = b[i] - a[i] * c_prime[i - 1];
        
        // c_prime is technically not needed for the last element, but computed for uniformity
        c_prime[i] = c[i] / denominator; 
        d_prime[i] = (d[i] - a[i] * d_prime[i - 1]) / denominator;
    }

    // --- Step 2: Back Substitution ---
    x[n - 1] = d_prime[n - 1];
    
    // Safe reverse iteration over an unsigned type. 
    // i goes from n-1 down to 1 inside the loop body, acting on index i-1.
    for (std::size_t i = n - 1; i-- > 0; ) {
        x[i] = d_prime[i] - c_prime[i] * x[i + 1];
    }
}