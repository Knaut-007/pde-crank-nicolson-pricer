#pragma once
#include <algorithm>

class OptionPayoff {
public:
    virtual ~OptionPayoff() = default;
    
    // Pure virtual function overloading the function call operator
    virtual double operator()(double S) const = 0;
};

class PayoffCall : public OptionPayoff {
private:
    double K;

public:
    explicit PayoffCall(double strike) : K(strike) {}
    
    double operator()(double S) const override {
        return std::max(S - K, 0.0);
    }
};

class PayoffPut : public OptionPayoff {
private:
    double K;

public:
    explicit PayoffPut(double strike) : K(strike) {}
    
    double operator()(double S) const override {
        return std::max(K - S, 0.0);
    }
};