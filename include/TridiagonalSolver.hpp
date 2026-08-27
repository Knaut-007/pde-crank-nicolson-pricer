#pragma once
#include <vector>
#include <cstddef>

class TridiagonalSolver {
private:
    // Pre-allocated workspace vectors to prevent dynamic memory 
    // allocation during the high-frequency time-stepping loop.
    std::vector<double> c_prime;
    std::vector<double> d_prime;

public:
    // Constructor initializes the workspace to the grid size
    explicit TridiagonalSolver(std::size_t size);

    // Solves the tridiagonal system Ax = d.
    // a: lower diagonal (index 1 to N-1 used)
    // b: main diagonal (index 0 to N-1 used)
    // c: upper diagonal (index 0 to N-2 used)
    // d: right-hand side
    // x: pre-allocated output vector for the solution
    void solve(const std::vector<double>& a,
               const std::vector<double>& b,
               const std::vector<double>& c,
               const std::vector<double>& d,
               std::vector<double>& x);
};