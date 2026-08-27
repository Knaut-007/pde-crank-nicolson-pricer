#include <iostream>
#include <cmath>
#include <cassert>
#include <string>
#include <vector>
#include "../include/Grid.hpp"
#include "../include/OptionPayoff.hpp"
#include "../include/CrankNicolsonSolver.hpp"
#include "../include/BlackScholesExact.hpp"

// Helper function for linear interpolation on the price grid
double interpolate_price(double S, double dS, const std::vector<double>& prices) {
    double exact_idx = S / dS;
    std::size_t idx_low = static_cast<std::size_t>(std::floor(exact_idx));
    
    // Bounds check to prevent segmentation faults
    if (idx_low >= prices.size() - 1) return prices.back();
    if (exact_idx <= 0.0) return prices.front();
    
    std::size_t idx_high = idx_low + 1;
    double weight_high = exact_idx - static_cast<double>(idx_low);
    double weight_low = 1.0 - weight_high;
    
    return weight_low * prices[idx_low] + weight_high * prices[idx_high];
}

void run_test(const std::string& test_name, double S0, double K, double r, double sigma, double T, bool is_call, double tolerance) {
    Grid grid{};
    grid.S_max = K * 3.0; 
    grid.M = 400;       
    grid.T = T;
    grid.N = 1000;      
    
    CrankNicolsonSolver solver(grid, r, sigma);
    
    double exact_price = BlackScholesExact::price(S0, K, r, sigma, T, is_call);
    double numerical_price = 0.0;

    if (is_call) {
        PayoffCall call_payoff(K);
        PricingResult res = solver.solve(call_payoff, K, true, false);
        numerical_price = interpolate_price(S0, grid.dS(), res.price);
    } else {
        PayoffPut put_payoff(K);
        PricingResult res = solver.solve(put_payoff, K, false, false);
        numerical_price = interpolate_price(S0, grid.dS(), res.price);
    }

    double error = std::abs(exact_price - numerical_price);
    
    std::cout << "[TEST] " << test_name << " -> ";
    if (error <= tolerance) {
        std::cout << "PASS (Error: " << error << ")\n";
    } else {
        std::cout << "FAIL (Error: " << error << " > Tolerance: " << tolerance << ")\n";
        assert(error <= tolerance);
    }
}

int main() {
    std::cout << "Starting Convergence Tests...\n";
    std::cout << "--------------------------------\n";

    run_test("European Call ATM", 100.0, 100.0, 0.05, 0.20, 1.0, true, 0.005);
    run_test("European Put ATM",  100.0, 100.0, 0.05, 0.20, 1.0, false, 0.005);

    run_test("European Call Deep ITM", 150.0, 100.0, 0.05, 0.20, 1.0, true, 0.005);
    run_test("European Put Deep OTM", 150.0, 100.0, 0.05, 0.20, 1.0, false, 0.005);

    run_test("Call Short Maturity ATM", 100.0, 100.0, 0.05, 0.20, 0.05, true, 0.01);

    std::cout << "--------------------------------\n";
    std::cout << "All tests passed successfully.\n";
    return 0;
}