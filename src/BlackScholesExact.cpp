#include "BlackScholesExact.hpp"
#include <cmath>
#include <algorithm>

namespace BlackScholesExact {

    // Constants for normal distribution
    constexpr double INV_SQRT_2PI = 0.3989422804014327;
    constexpr double SQRT_HALF = 0.7071067811865476;

    double norm_cdf(double x) noexcept {
        return 0.5 * std::erfc(-x * SQRT_HALF);
    }

    double norm_pdf(double x) noexcept {
        return INV_SQRT_2PI * std::exp(-0.5 * x * x);
    }

    // Helper for d1 calculation to prevent code duplication
    static double calculate_d1(double S, double K, double r, double sigma, double T) noexcept {
        return (std::log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
    }

    double price(double S, double K, double r, double sigma, double T, bool is_call) noexcept {
        if (T <= 0.0) {
            return is_call ? std::max(S - K, 0.0) : std::max(K - S, 0.0);
        }

        double d1 = calculate_d1(S, K, r, sigma, T);
        double d2 = d1 - sigma * std::sqrt(T);

        if (is_call) {
            return S * norm_cdf(d1) - K * std::exp(-r * T) * norm_cdf(d2);
        } else {
            return K * std::exp(-r * T) * norm_cdf(-d2) - S * norm_cdf(-d1);
        }
    }

    double delta(double S, double K, double r, double sigma, double T, bool is_call) noexcept {
        if (T <= 0.0) {
            if (is_call) return (S >= K) ? 1.0 : 0.0;
            else return (S <= K) ? -1.0 : 0.0;
        }

        double d1 = calculate_d1(S, K, r, sigma, T);
        return is_call ? norm_cdf(d1) : norm_cdf(d1) - 1.0;
    }

    double gamma(double S, double K, double r, double sigma, double T) noexcept {
        if (T <= 0.0) return 0.0; 

        double d1 = calculate_d1(S, K, r, sigma, T);
        return norm_pdf(d1) / (S * sigma * std::sqrt(T));
    }

    double theta(double S, double K, double r, double sigma, double T, bool is_call) noexcept {
        if (T <= 0.0) return 0.0;

        double d1 = calculate_d1(S, K, r, sigma, T);
        double d2 = d1 - sigma * std::sqrt(T);

        double term1 = -(S * norm_pdf(d1) * sigma) / (2.0 * std::sqrt(T));
        double term2 = r * K * std::exp(-r * T);

        if (is_call) {
            return term1 - term2 * norm_cdf(d2);
        } else {
            return term1 + term2 * norm_cdf(-d2);
        }
    }
}