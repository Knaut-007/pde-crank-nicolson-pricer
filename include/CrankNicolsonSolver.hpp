#pragma once
#include "Grid.hpp"
#include "OptionPayoff.hpp"
#include "TridiagonalSolver.hpp"
#include <vector>
#include <cstddef>

struct PricingResult {
    std::vector<double> price;
    std::vector<double> delta;
    std::vector<double> gamma;
    std::vector<double> theta;
};

class CrankNicolsonSolver {
private:
    Grid grid;
    double r;
    double sigma;
    TridiagonalSolver solver;

    std::vector<double> a;
    std::vector<double> b;
    std::vector<double> c;
    std::vector<double> rhs;
    std::vector<double> inner_solution;

    std::vector<double> v_old;
    std::vector<double> v_new;

    std::vector<double> alpha_vec;
    std::vector<double> beta_vec;
    std::vector<double> gamma_vec;

    void apply_boundary_conditions(std::size_t time_step, double K, bool is_call);

public:
    CrankNicolsonSolver(const Grid& grid_params, double risk_free_rate, double volatility);
    
    // Now returns the full PricingResult containing Price, Delta, Gamma, Theta arrays
    PricingResult solve(const OptionPayoff& payoff, double K, bool is_call, bool is_american = false);
};