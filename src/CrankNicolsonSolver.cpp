#include "CrankNicolsonSolver.hpp"
#include <cmath>
#include <algorithm>

CrankNicolsonSolver::CrankNicolsonSolver(const Grid& grid_params, double risk_free_rate, double volatility)
    : grid(grid_params), 
      r(risk_free_rate), 
      sigma(volatility), 
      solver(grid_params.M - 1),
      a(grid_params.M - 1, 0.0),
      b(grid_params.M - 1, 0.0),
      c(grid_params.M - 1, 0.0),
      rhs(grid_params.M - 1, 0.0),
      inner_solution(grid_params.M - 1, 0.0),
      v_old(grid_params.M + 1, 0.0),
      v_new(grid_params.M + 1, 0.0),
      alpha_vec(grid_params.M + 1, 0.0),
      beta_vec(grid_params.M + 1, 0.0),
      gamma_vec(grid_params.M + 1, 0.0) 
{
    double dt = grid.dt();
    for (std::size_t j = 1; j < grid.M; ++j) {
        double j_dbl = static_cast<double>(j);
        double j_sq = j_dbl * j_dbl;
        
        alpha_vec[j] = 0.25 * dt * (sigma * sigma * j_sq - r * j_dbl);
        beta_vec[j]  = -0.5 * dt * (sigma * sigma * j_sq + r);
        gamma_vec[j] = 0.25 * dt * (sigma * sigma * j_sq + r * j_dbl);
        
        std::size_t i = j - 1;
        a[i] = -alpha_vec[j];
        b[i] = 1.0 - beta_vec[j];
        c[i] = -gamma_vec[j];
    }
}

void CrankNicolsonSolver::apply_boundary_conditions(std::size_t k, double K, bool is_call) {
    double tau = static_cast<double>(k) * grid.dt(); 
    
    if (is_call) {
        v_new[0] = 0.0; 
        v_new[grid.M] = grid.S_max - K * std::exp(-r * tau); 
    } else {
        v_new[0] = K * std::exp(-r * tau);
        v_new[grid.M] = 0.0;
    }
}

PricingResult CrankNicolsonSolver::solve(const OptionPayoff& payoff, double K, bool is_call, bool is_american) {
    for (std::size_t j = 0; j <= grid.M; ++j) {
        double S = static_cast<double>(j) * grid.dS();
        v_old[j] = payoff(S);
        v_new[j] = v_old[j];
    }

    std::vector<double> v_prev_time(grid.M + 1, 0.0);

    for (std::size_t k = 1; k <= grid.N; ++k) {
        
        // Capture the price surface one time-step before today (t = dt) for Theta
        if (k == grid.N) {
            v_prev_time = v_old; 
        }

        apply_boundary_conditions(k, K, is_call);

        for (std::size_t j = 1; j < grid.M; ++j) {
            std::size_t i = j - 1;
            rhs[i] = alpha_vec[j] * v_old[j - 1] + 
                     (1.0 + beta_vec[j]) * v_old[j] + 
                     gamma_vec[j] * v_old[j + 1];
        }

        rhs[0] += alpha_vec[1] * v_new[0];
        rhs[grid.M - 2] += gamma_vec[grid.M - 1] * v_new[grid.M];

        solver.solve(a, b, c, rhs, inner_solution);

        for (std::size_t j = 1; j < grid.M; ++j) {
            v_new[j] = inner_solution[j - 1];
        }

        if (is_american) {
            for (std::size_t j = 1; j < grid.M; ++j) {
                double S = static_cast<double>(j) * grid.dS();
                double intrinsic = payoff(S);
                if (v_new[j] < intrinsic) {
                    v_new[j] = intrinsic;
                }
            }
        }

        v_old = v_new; 
    }

    // --- Compute Greeks ---
    PricingResult res;
    res.price = v_new;
    res.delta.assign(grid.M + 1, 0.0);
    res.gamma.assign(grid.M + 1, 0.0);
    res.theta.assign(grid.M + 1, 0.0);

    double dS = grid.dS();
    double dt = grid.dt();

    // Central differences for inner nodes
    for (std::size_t j = 1; j < grid.M; ++j) {
        res.delta[j] = (v_new[j + 1] - v_new[j - 1]) / (2.0 * dS);
        res.gamma[j] = (v_new[j + 1] - 2.0 * v_new[j] + v_new[j - 1]) / (dS * dS);
        // Theta = dV/dt. v_prev_time is tomorrow (t = dt), v_new is today (t = 0)
        res.theta[j] = (v_prev_time[j] - v_new[j]) / dt;
    }

    // Forward/Backward differences for boundaries
    res.delta[0] = (v_new[1] - v_new[0]) / dS;
    res.delta[grid.M] = (v_new[grid.M] - v_new[grid.M - 1]) / dS;
    res.theta[0] = (v_prev_time[0] - v_new[0]) / dt;
    res.theta[grid.M] = (v_prev_time[grid.M] - v_new[grid.M]) / dt;

    return res;
}