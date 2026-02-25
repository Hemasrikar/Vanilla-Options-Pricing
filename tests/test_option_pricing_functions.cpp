#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "option_pricing_functions.h"

using namespace option_pricing;

// error tolerance for floating point comparisons
#define EPSILON 1e-14

void european_call_error(double S0, double volatility, double strike_price, double risk_free_rate, double dividend_yield, double expiration_time, unsigned int depth)
{
	double delta_t = expiration_time / (double) depth;

    REQUIRE(delta_t < (volatility * volatility) / ((risk_free_rate - dividend_yield) * (risk_free_rate - dividend_yield)));

    // get induction and recursion answers for the same option pricing problem
	double induction_answer = price_vanilla_option_european_induction_call
	  (depth, S0, risk_free_rate,
		volatility, strike_price, dividend_yield,
		expiration_time);

	double recursion_answer = price_vanilla_option_european_recursion_call(
		depth, S0, risk_free_rate,
		volatility, strike_price, dividend_yield,
		expiration_time);

    // check answers are equal within the tolerance epsilon
    REQUIRE(induction_answer == Approx(recursion_answer).epsilon(EPSILON));
}

void european_put_error(double S0, double volatility, double strike_price, double risk_free_rate, double dividend_yield, double expiration_time, unsigned int depth)
{
	double delta_t = expiration_time / (double) depth;

    REQUIRE(delta_t < (volatility * volatility) / ((risk_free_rate - dividend_yield) * (risk_free_rate - dividend_yield)));

    // get induction and recursion answers for the same option pricing problem
	double induction_answer = price_vanilla_option_european_induction_put
	  (depth, S0, risk_free_rate,
		volatility, strike_price, dividend_yield,
		expiration_time);

	double recursion_answer = price_vanilla_option_european_recursion_put(
		depth, S0, risk_free_rate,
		volatility, strike_price, dividend_yield,
		expiration_time);

    // check answers are equal within the tolerance epsilon
    REQUIRE(induction_answer == Approx(recursion_answer).epsilon(EPSILON));
}

void american_call_error(double S0, double volatility, double strike_price, double risk_free_rate, double dividend_yield, double expiration_time, unsigned int depth)
{
	double delta_t = expiration_time / (double) depth;

    REQUIRE(delta_t < (volatility * volatility) / ((risk_free_rate - dividend_yield) * (risk_free_rate - dividend_yield)));

    // get induction and recursion answers for the same option pricing problem
	double induction_answer = price_vanilla_option_american_induction_call
	  (depth, S0, risk_free_rate,
		volatility, strike_price, dividend_yield,
		expiration_time);

	double recursion_answer = price_vanilla_option_american_recursion_call(
		depth, S0, risk_free_rate,
		volatility, strike_price, dividend_yield,
		expiration_time);

    // check answers are equal within the tolerance epsilon
    REQUIRE(induction_answer == Approx(recursion_answer).epsilon(EPSILON));
}

void american_put_error(double S0, double volatility, double strike_price, double risk_free_rate, double dividend_yield, double expiration_time, unsigned int depth)
{
	double delta_t = expiration_time / (double) depth;

    REQUIRE(delta_t < (volatility * volatility) / ((risk_free_rate - dividend_yield) * (risk_free_rate - dividend_yield)));

    // get induction and recursion answers for the same option pricing problem
	double induction_answer = price_vanilla_option_american_induction_put
	  (depth, S0, risk_free_rate,
		volatility, strike_price, dividend_yield,
		expiration_time);

	double recursion_answer = price_vanilla_option_american_recursion_put(
		depth, S0, risk_free_rate,
		volatility, strike_price, dividend_yield,
		expiration_time);

    // check answers are equal within the tolerance epsilon
    REQUIRE(induction_answer == Approx(recursion_answer).epsilon(EPSILON));
}


// EUROPEAN CALL OPTION TESTS

TEST_CASE("european call depth 1", "[european_call]")
{
    european_call_error(100.0, 0.05, 95, 0.02, 0.05, 1, 1);
}

TEST_CASE("european call depth 5", "[european_call]")
{
    european_call_error(100.0, 0.05, 95, 0.02, 0.05, 1, 5);
}

TEST_CASE("european call depth 10", "[european_call]")
{
    european_call_error(100.0, 0.05, 95, 0.02, 0.05, 1, 10);
}

TEST_CASE("european call high volatility", "[european_call]")
{
    european_call_error(100.0, 0.5, 100, 0.05, 0.01, 1, 5);
}

TEST_CASE("european call low volatility", "[european_call]")
{
    european_call_error(100.0, 0.01, 100, 0.05, 0.01, 1, 20);
}

TEST_CASE("european call short expiry", "[european_call]")
{
    european_call_error(100.0, 0.2, 100, 0.05, 0.01, 0.25, 5);
}

TEST_CASE("european call long expiry", "[european_call]")
{
    european_call_error(100.0, 0.2, 100, 0.05, 0.01, 5, 5);
}

TEST_CASE("european call with dividend yield", "[european_call]")
{
    european_call_error(100.0, 0.2, 100, 0.05, 0.03, 1, 5);
}

TEST_CASE("european call high interest rate", "[european_call]")
{
    european_call_error(100.0, 0.2, 100, 0.1, 0.01, 1, 5);
}

// EUROPEAN PUT OPTION TESTS

TEST_CASE("european put depth 1", "[european_put]")
{
    european_put_error(100.0, 0.05, 105, 0.02, 0.05, 1, 1);
}

TEST_CASE("european put depth 5", "[european_put]")
{
    european_put_error(100.0, 0.05, 105, 0.02, 0.05, 1, 5);
}

TEST_CASE("european put depth 10", "[european_put]")
{
    european_put_error(100.0, 0.05, 105, 0.02, 0.05, 1, 10);
}

TEST_CASE("european put high volatility", "[european_put]")
{
    european_put_error(100.0, 0.5, 100, 0.05, 0.01, 1, 5);
}

TEST_CASE("european put low volatility", "[european_put]")
{
    european_put_error(100.0, 0.01, 100, 0.05, 0.01, 1, 20);
}

TEST_CASE("european put short expiry", "[european_put]")
{
    european_put_error(100.0, 0.2, 100, 0.05, 0.01, 0.25, 5);
}

TEST_CASE("european put long expiry", "[european_put]")
{
    european_put_error(100.0, 0.2, 100, 0.05, 0.01, 5, 5);
}

TEST_CASE("european put with dividend yield", "[european_put]")
{
    european_put_error(100.0, 0.2, 100, 0.05, 0.03, 1, 5);
}

TEST_CASE("european put high interest rate", "[european_put]")
{
    european_put_error(100.0, 0.2, 100, 0.1, 0.01, 1, 5);
}

// AMERICAN CALL OPTION TESTS

TEST_CASE("american call depth 1", "[american_call]")
{
    american_call_error(100.0, 0.05, 95, 0.02, 0.05, 1, 1);
}

TEST_CASE("american call depth 5", "[american_call]")
{
    american_call_error(100.0, 0.05, 95, 0.02, 0.05, 1, 5);
}

TEST_CASE("american call depth 10", "[american_call]")
{
    american_call_error(100.0, 0.05, 95, 0.02, 0.05, 1, 10);
}

TEST_CASE("american call high volatility", "[american_call]")
{
    american_call_error(100.0, 0.5, 100, 0.05, 0.01, 1, 5);
}

TEST_CASE("american call low volatility", "[american_call]")
{
    american_call_error(100.0, 0.01, 100, 0.05, 0.01, 1, 20);
}

TEST_CASE("american call short expiry", "[american_call]")
{
    american_call_error(100.0, 0.2, 100, 0.05, 0.01, 0.25, 5);
}

TEST_CASE("american call long expiry", "[american_call]")
{
    american_call_error(100.0, 0.2, 100, 0.05, 0.01, 5, 5);
}

TEST_CASE("american call with dividend yield", "[american_call]")
{
    american_call_error(100.0, 0.2, 100, 0.05, 0.03, 1, 5);
}

TEST_CASE("american call high interest rate", "[american_call]")
{
    american_call_error(100.0, 0.2, 100, 0.1, 0.01, 1, 5);
}

// AMERICAN PUT OPTION TESTS

TEST_CASE("american put depth 1", "[american_put]")
{
    american_put_error(100.0, 0.05, 105, 0.02, 0.05, 1, 1);
}

TEST_CASE("american put depth 5", "[american_put]")
{
    american_put_error(100.0, 0.05, 105, 0.02, 0.05, 1, 5);
}

TEST_CASE("american put depth 10", "[american_put]")
{
    american_put_error(100.0, 0.05, 105, 0.02, 0.05, 1, 10);
}

TEST_CASE("american put high volatility", "[american_put]")
{
    american_put_error(100.0, 0.5, 100, 0.05, 0.01, 1, 5);
}

TEST_CASE("american put low volatility", "[american_put]")
{
    american_put_error(100.0, 0.01, 100, 0.05, 0.01, 1, 20);
}

TEST_CASE("american put short expiry", "[american_put]")
{
    american_put_error(100.0, 0.2, 100, 0.05, 0.01, 0.25, 5);
}

TEST_CASE("american put long expiry", "[american_put]")
{
    american_put_error(100.0, 0.2, 100, 0.05, 0.01, 5, 5);
}

TEST_CASE("american put with dividend yield", "[american_put]")
{
    american_put_error(100.0, 0.2, 100, 0.05, 0.03, 1, 5);
}

TEST_CASE("american put high interest rate", "[american_put]")
{
    american_put_error(100.0, 0.2, 100, 0.1, 0.01, 1, 5);
}
