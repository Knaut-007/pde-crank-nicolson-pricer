#include <iostream>
#include <iomanip>
#include <cmath>
#include "Grid.hpp"
#include "OptionPayoff.hpp"
#include "CrankNicolsonSolver.hpp"
#include "BlackScholesExact.hpp"

int main() {
    double S0 = 100.0;
    double K = 100.0;
    double r = 0.05;
    double sigma = 0.2;
    double T = 1.0;
    
    Grid grid{};
    grid.S_max = 300.0; 
    grid.M = 300;       
    grid.T = T;
    grid.N = 1000;      
    
    PayoffCall call_payoff(K);
    CrankNicolsonSolver cn_solver(grid, r, sigma);
    
    // Compute Option Price Surface and Greeks
    PricingResult num_res = cn_solver.solve(call_payoff, K, true, false);
    
    std::size_t s0_idx = static_cast<std::size_t>(std::round(S0 / grid.dS()));
    
    // Compute Exact Analytical Values
    double ex_price = BlackScholesExact::price(S0, K, r, sigma, T, true);
    double ex_delta = BlackScholesExact::delta(S0, K, r, sigma, T, true);
    double ex_gamma = BlackScholesExact::gamma(S0, K, r, sigma, T);
    double ex_theta = BlackScholesExact::theta(S0, K, r, sigma, T, true);
    
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "--- Crank-Nicolson PDE Pricer Analytics ---\n";
    std::cout << "S0: " << S0 << " | K: " << K << " | r: " << r << " | sigma: " << sigma << " | T: " << T << "\n";
    std::cout << "-------------------------------------------\n";
    std::cout << "Metric  | Exact BS    | Numerical   | Abs Error\n";
    std::cout << "-------------------------------------------\n";
    
    std::cout << "Price   | " << std::setw(11) << ex_price 
              << " | " << std::setw(11) << num_res.price[s0_idx] 
              << " | " << std::abs(ex_price - num_res.price[s0_idx]) << "\n";
              
    std::cout << "Delta   | " << std::setw(11) << ex_delta 
              << " | " << std::setw(11) << num_res.delta[s0_idx] 
              << " | " << std::abs(ex_delta - num_res.delta[s0_idx]) << "\n";
              
    std::cout << "Gamma   | " << std::setw(11) << ex_gamma 
              << " | " << std::setw(11) << num_res.gamma[s0_idx] 
              << " | " << std::abs(ex_gamma - num_res.gamma[s0_idx]) << "\n";
              
    std::cout << "Theta   | " << std::setw(11) << ex_theta 
              << " | " << std::setw(11) << num_res.theta[s0_idx] 
              << " | " << std::abs(ex_theta - num_res.theta[s0_idx]) << "\n";
    
    return 0;
}