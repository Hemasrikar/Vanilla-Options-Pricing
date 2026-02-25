#define CATCH_CONFIG_MAIN
#define CATCH_CONFIG_ENABLE_BENCHMARKING
#include "catch.hpp"

#include "option_pricing_functions.h"

using namespace option_pricing;

TEST_CASE("Benchmark recursion vs induction", "[benchmark]")
{
    double S0 = 100.0;
    double volatility = 0.05;
    double strike_price = 95;
    double dividend_yield = 0.05;
    double risk_free_rate = 0.02;
    double expiration_time = 1;

    //////////////////////////////////////////
    // Induction
    //////////////////////////////////////////
    
    BENCHMARK("induction european depth 5")
    {
        return price_vanilla_option_european_induction_call(5, S0, risk_free_rate,
                                                            volatility, strike_price, dividend_yield,
                                                            expiration_time);
    };

    BENCHMARK("induction european depth 10")
    {
        return price_vanilla_option_european_induction_call(10, S0, risk_free_rate,
                                                            volatility, strike_price, dividend_yield,
                                                            expiration_time);
    };
    BENCHMARK("induction european depth 15")
    {
        return price_vanilla_option_european_induction_call(15, S0, risk_free_rate,
                                                            volatility, strike_price, dividend_yield,
                                                            expiration_time);
    };
    BENCHMARK("induction european depth 20")
    {
        return price_vanilla_option_european_induction_call(20, S0, risk_free_rate,
                                                            volatility, strike_price, dividend_yield,
                                                            expiration_time);
    };

    //////////////////////////////////////////
    // recursion
    //////////////////////////////////////////

    BENCHMARK("recursion european depth 5")
    {
        return price_vanilla_option_european_recursion_call(1, S0, risk_free_rate,
                                                            volatility, strike_price, dividend_yield,
                                                            expiration_time);
    };

    BENCHMARK("recursion european depth 10")
    {
        return price_vanilla_option_european_recursion_call(10, S0, risk_free_rate,
                                                            volatility, strike_price, dividend_yield,
                                                            expiration_time);
    };
    BENCHMARK("recursion european depth 15")
    {
        return price_vanilla_option_european_recursion_call(15, S0, risk_free_rate,
                                                            volatility, strike_price, dividend_yield,
                                                            expiration_time);
    };
        BENCHMARK("recursion european depth 20")
    {
        return price_vanilla_option_european_recursion_call(20, S0, risk_free_rate,
                                                            volatility, strike_price, dividend_yield,
                                                            expiration_time);
    };
}



// TASK 5 BENCHMARKS: Volatility and Strike Range Pricing

TEST_CASE("Benchmark Task 5: Volatility & Strike Range (2D Array)", "[benchmark_task5]")
{
    double S0 = 100.0;
    double dividend_yield = 0.01;
    double risk_free_rate = 0.05;
    double expiration_time = 1.0;

    // Arrays of different sizes
    std::vector<double> vol_range_100;
    std::vector<double> vol_range_200;
    std::vector<double> vol_range_500;
    std::vector<double> strike_range_100;
    std::vector<double> strike_range_200;
    std::vector<double> strike_range_500;

    // volatilities

    for (int i = 0; i < 100; ++i) {
        vol_range_100.push_back(0.05 + i * 0.01);
    }

    for (int i = 0; i < 200; ++i) {
        vol_range_200.push_back(0.05 + i * 0.005);
    }

    for (int i = 0; i < 500; ++i) {
        vol_range_500.push_back(0.05 + i * 0.002);
    }

    // Strik prices
    
    for (int i = 0; i < 100; ++i) {
        strike_range_100.push_back(80.0 + i * 4.0);
    }

    for (int i = 0; i < 200; ++i) {
        strike_range_200.push_back(80.0 + i * 2.0);
    }

    for (int i = 0; i < 500; ++i) {
        strike_range_500.push_back(80.0 + i * 0.8);
    }

    BENCHMARK("Pricing Range: 10000 (100 vols, 100 strikes)")
    {
        return price_vanilla_option_european_induction_call(
            S0, risk_free_rate, vol_range_100, strike_range_100, dividend_yield, expiration_time);
    };

    BENCHMARK("Pricing Range: 40000 (200 vols, 200 strikes)")
    {
        return price_vanilla_option_european_induction_call(
            S0, risk_free_rate, vol_range_200, strike_range_200, dividend_yield, expiration_time);
    };

    BENCHMARK("Pricing Range: 250000 (500 vols, 500 strikes)")
    {
        return price_vanilla_option_european_induction_call(
            S0, risk_free_rate, vol_range_500, strike_range_500, dividend_yield, expiration_time);
    };

    std::vector<double> strike_range_1000;
    for (int i = 0; i < 1000; ++i) {
        strike_range_1000.push_back(80.0 + i * 0.04);
    }

    BENCHMARK("Pricing Range: 500000 (500 vols, 1000 strikes)")
    {
        return price_vanilla_option_european_induction_call(
            S0, risk_free_rate, vol_range_500, strike_range_1000, dividend_yield, expiration_time);
    };
}
