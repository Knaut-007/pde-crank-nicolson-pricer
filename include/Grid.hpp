#pragma once
#include <cstddef>

struct Grid {
    double S_max;
    std::size_t M; // Spatial steps
    double T;      // Time to maturity
    std::size_t N; // Time steps

    double dS() const noexcept { 
        return S_max / static_cast<double>(M); 
    }
    double dt() const noexcept { 
        return T / static_cast<double>(N); 
    }
};