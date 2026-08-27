#pragma once

namespace BlackScholesExact {
    // Statistical helper functions
    double norm_cdf(double x) noexcept;
    double norm_pdf(double x) noexcept;

    // Core analytical pricing and Greeks
    double price(double S, double K, double r, double sigma, double T, bool is_call) noexcept;
    double delta(double S, double K, double r, double sigma, double T, bool is_call) noexcept;
    double gamma(double S, double K, double r, double sigma, double T) noexcept;
    double theta(double S, double K, double r, double sigma, double T, bool is_call) noexcept;
}