#include <cmath>
#include <iostream>
#include <iomanip>
#include "option_pricing_functions.h"

namespace option_pricing {

void print_convergence_european_call(
    const double S0,
    const double volatility,
    const double strike_price,
    const double dividend_yield,
    const double risk_free_rate,
    const double expiration_time,
    const unsigned int depth) {
    
    const double delta_t = expiration_time / static_cast<double>(depth);

    // Check that choice of delta t is valid
    if (delta_t >= (volatility * volatility) / 
        ((risk_free_rate - dividend_yield) * (risk_free_rate - dividend_yield))) {
        std::cout << "Chosen depth is too small\n";
        return;
    }

    double C_exact{}, P_exact{};

    // Price put and call options for the current params using black-scholes exact solution
    price_vanilla_option_european_bs(
        S0, risk_free_rate,
        volatility, strike_price, dividend_yield,
        expiration_time, &C_exact, &P_exact);

    const double C_numerical = price_vanilla_option_european_induction_call(
        depth, S0, risk_free_rate,
        volatility, strike_price, dividend_yield,
        expiration_time);

    const double P_numerical = price_vanilla_option_european_induction_put(
        depth, S0, risk_free_rate,
        volatility, strike_price, dividend_yield,
        expiration_time);

    const double C_error = std::abs(C_exact - C_numerical);
    const double P_error = std::abs(P_exact - P_numerical);

    std::cout << depth << ","
              << std::fixed << std::setprecision(6)
              << C_numerical << ","
              << C_exact << ","
              << C_error << ","
              << P_numerical << ","
              << P_exact << ","
              << P_error << "\n";
}

} // namespace option_pricing

int main() {
    // Set up variables

    // Initial asset price
    const double S0 = 100.0;

    const double volatility = 0.05;

    const double strike_price = 95.0;

    // Annual yield proportion from dividend
    const double dividend_yield = 0.05;

    // Annual risk free yield proportion
    const double risk_free_rate = 0.02;

    // 1 year expiration time
    const double expiration_time = 1.0;

    // Check the accuracy with respect to Black Scholes solution as depth increases
    
    std::cout << "Depth,Call Numerical,Call BS,Call error,Put Numerical,Put BS,Put error\n";
    
    for (int depth = 10; depth < 10000; depth += 10) {
        option_pricing::print_convergence_european_call(
            S0, volatility, strike_price,
            dividend_yield, risk_free_rate, expiration_time,
            depth);
    }

    return 0;
}