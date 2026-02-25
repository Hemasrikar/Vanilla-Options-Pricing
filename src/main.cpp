#include <cmath>
#include <iostream>
#include <iomanip>
#include "option_pricing_functions.h"

constexpr double EPSILON = 1e-14;

using namespace option_pricing;

int example_usage() {

    // initial asset price
    const double S0 = 100.0;

    const double volatility = 0.05;

    const double strike_price = 95.0;

    // annual yield proportion from dividend
    const double dividend_yield = 0.05;

    // annual risk free yield proportion
    const double risk_free_rate = 0.02;

    // 1 year expiration time
    const double expiration_time = 1.0;

    // depth of binomial tree
    const unsigned int depth = 20;

    // length of time steps in discretisation
    const double delta_t = expiration_time / static_cast<double>(depth);

    // check that choice of delta t is valid
    if (delta_t >= (volatility * volatility) / 
        ((risk_free_rate - dividend_yield) * (risk_free_rate - dividend_yield))) {
        std::cout << "Chosen depth is too small\n";
        return 1;
    }


    // Calculate european call option price with both methods
  
    const double result1 = price_vanilla_option_european_induction_call(
        depth, S0, risk_free_rate,
        volatility, strike_price, dividend_yield,
        expiration_time);

    const double result2 = price_vanilla_option_european_recursion_call(
        depth, S0, risk_free_rate,
        volatility, strike_price, dividend_yield,
        expiration_time);

    const double error_european_call = std::abs(result2 - result1);

    // Print results

    std::cout << "CALL OPTIONS\n"
              << std::fixed << std::setprecision(6)
              << "error = " << error_european_call << '\n'
              << "Induction = " << result1 << '\n'
              << "Recursion = " << result2 << '\n';

    if (error_european_call > EPSILON) {
        std::cout << "TEST FAILED\n";
        return 1;
    } else {
        std::cout << "TEST SUCCESS\n";
        return 0;
    }
}

int main() {
    return example_usage();
}