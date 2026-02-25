#define _USE_MATH_DEFINES
#include <cmath>
#include <algorithm>
#include <functional>
#include <vector>

#include "option_pricing_functions.h"

namespace option_pricing
{
	using exercise_profit = std::function<double(double, double)>;
	

	double call_exercise_profit(double strike_price, double spot_price)
	{
		return std::max(spot_price - strike_price, 0.0);
	}

	double put_exercise_profit(double strike_price, double spot_price)
	{
		return std::max(strike_price - spot_price, 0.0);
	}

	double normal_CDF(double x)
	{
		return 0.5 * erfc(-x * M_SQRT1_2);
	}

	void price_vanilla_option_european_bs(double S0, double r,
										  double volatility, double strike_price, double dividend_yield,
										  double expiration_time, double *call_price, double *put_price)
	{
		// Price European call and put via Black-Scholes with continuous dividend yield.
		// To handles edge-cases of zero time and zero volatility

		double T = expiration_time;
		if (T <= 0.0) {
			if (call_price) *call_price = call_exercise_profit(strike_price, S0);
			if (put_price) *put_price = put_exercise_profit(strike_price, S0);
			return;
		}

		// To handle zero volatility (deterministic forward)
		double sigma = volatility;
		double sqrtT = std::sqrt(T);
		if (sigma <= 0.0 || sigma * sqrtT < 1e-12) {
			double F = S0 * std::exp((r - dividend_yield) * T);
			double discountedDiff = std::exp(-r * T) * std::max(F - strike_price, 0.0);
			if (call_price) *call_price = discountedDiff;
			if (put_price) *put_price = std::exp(-r * T) * std::max(strike_price - F, 0.0);
			return;
		}

		// Black-Scholes with continuous dividend yield
		double volSqrtT = sigma * sqrtT;
		double d1 = (std::log(S0 / strike_price) + (r - dividend_yield + 0.5 * sigma * sigma) * T) / volSqrtT;
		double d2 = d1 - volSqrtT;
		double Nd1 = normal_CDF(d1);
		double Nd2 = normal_CDF(d2);
		double nNd1 = normal_CDF(-d1);
		double nNd2 = normal_CDF(-d2);

		if (call_price)
			*call_price = S0 * std::exp(-dividend_yield * T) * Nd1 - strike_price * std::exp(-r * T) * Nd2;
		if (put_price)
			*put_price = strike_price * std::exp(-r * T) * nNd2 - S0 * std::exp(-dividend_yield * T) * nNd1;
	}

	double price_vanilla_option_european_recursion(unsigned int i, unsigned int j,
												   unsigned int depth, double S0, double r,
												   double volatility, double strike_price, double dividend_yield,
												   double expiration_time, exercise_profit exercise_profit_calculator)
	{

		// If no steps, option is exercised immediately
		if (depth == 0) {
			return exercise_profit_calculator(strike_price, S0);
		}

		// To check if terminal node is reached
		if (i == depth) {
			double up_moves = static_cast<double>(j);
			double down_moves = static_cast<double>(i - j);
			double dt = expiration_time / static_cast<double>(depth);
			double u = std::exp(volatility * std::sqrt(dt));
			double d = 1.0 / u;
			double spot = S0 * std::pow(u, up_moves) * std::pow(d, down_moves);
			return exercise_profit_calculator(strike_price, spot);
		}

		double dt = expiration_time / static_cast<double>(depth);
		double u = std::exp(volatility * std::sqrt(dt));
		double d = 1.0 / u;
		double disc = std::exp(-r * dt);
		// Risk-neutral probability adjusted for continuous dividend yield
		double p = (std::exp((r - dividend_yield) * dt) - d) / (u - d);
		if (p < 0.0) p = 0.0;
		if (p > 1.0) p = 1.0;

		double up = price_vanilla_option_european_recursion(i + 1, j + 1, depth, S0, r, volatility, strike_price, dividend_yield, expiration_time, exercise_profit_calculator);
		double down = price_vanilla_option_european_recursion(i + 1, j, depth, S0, r, volatility, strike_price, dividend_yield, expiration_time, exercise_profit_calculator);

		return disc * (p * up + (1.0 - p) * down);
	}

	double price_vanilla_option_american_recursion(unsigned int i, unsigned int j,
												   unsigned int depth, double S0, double r,
												   double volatility, double strike_price, double dividend_yield,
												   double expiration_time, exercise_profit exercise_profit_calculator)
	{
		// Immediate exercise if there are no steps
		if (depth == 0) {
			return exercise_profit_calculator(strike_price, S0);
		}

		// To check if terminal node is reached
		if (i == depth) {
			double up_moves = static_cast<double>(j);
			double down_moves = static_cast<double>(i - j);
			double dt = expiration_time / static_cast<double>(depth);
			double u = std::exp(volatility * std::sqrt(dt));
			double d = 1.0 / u;
			double spot = S0 * std::pow(u, up_moves) * std::pow(d, down_moves);
			return exercise_profit_calculator(strike_price, spot);
		}

		double dt = expiration_time / static_cast<double>(depth);
		double u = std::exp(volatility * std::sqrt(dt));
		double d = 1.0 / u;
		double disc = std::exp(-r * dt);
		// Risk-neutral probability adjusted for continuous dividend yield
		double p = (std::exp((r - dividend_yield) * dt) - d) / (u - d);
		if (p < 0.0) p = 0.0;
		if (p > 1.0) p = 1.0;

		double cont_up = price_vanilla_option_american_recursion(i + 1, j + 1, depth, S0, r, volatility, strike_price, dividend_yield, expiration_time, exercise_profit_calculator);
		double cont_down = price_vanilla_option_american_recursion(i + 1, j, depth, S0, r, volatility, strike_price, dividend_yield, expiration_time, exercise_profit_calculator);
		double continuation = disc * (p * cont_up + (1.0 - p) * cont_down);

		// Spot price at this node
		double spot = S0 * std::pow(u, static_cast<double>(j)) * std::pow(d, static_cast<double>(i - j));
		double exercise = exercise_profit_calculator(strike_price, spot);

		return std::max(exercise, continuation);
	}

	double price_vanilla_option_european_induction(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time, exercise_profit exercise_profit_calculator)
	{
		// Array to store the option values at each timestep
		std::vector<double> depth_values(depth + 1, 0.0);

		// To handle trivial case
		double T = expiration_time;
		if (depth == 0 || T <= 0.0) {
			return exercise_profit_calculator(strike_price, S0);
		}

		double dt = T / static_cast<double>(depth);
		double u = std::exp(volatility * std::sqrt(dt));
		double d = 1.0 / u;
		double disc = std::exp(-r * dt);
		double p = (std::exp((r - dividend_yield) * dt) - d) / (u - d);
		if (p < 0.0) p = 0.0;
		if (p > 1.0) p = 1.0;

		// Terminal payoff
		for (unsigned int j = 0; j <= depth; ++j) {
			double spot = S0 * std::pow(u, static_cast<double>(j)) * std::pow(d, static_cast<double>(depth - j));
			// payoff at maturity for node (depth, j)
			depth_values[j] = exercise_profit_calculator(strike_price, spot);
		}

		// Backward induction: roll option values back to present by discounted expectation
		for (int i = static_cast<int>(depth) - 1; i >= 0; --i) {
			for (unsigned int j = 0; j <= static_cast<unsigned int>(i); ++j) {
				depth_values[j] = disc * (p * depth_values[j + 1] + (1.0 - p) * depth_values[j]);
			}
		}

		double ret = depth_values[0];
		return ret;
	}

	double price_vanilla_option_american_induction(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time, exercise_profit exercise_profit_calculator)
	{
		// Array to store the option values at each timestep
		std::vector<double> depth_values(depth + 1, 0.0);

		// To handle trivial case
		double T = expiration_time;
		if (depth == 0 || T <= 0.0) {
			return exercise_profit_calculator(strike_price, S0);
		}

		double dt = T / static_cast<double>(depth);
		double u = std::exp(volatility * std::sqrt(dt));
		double d = 1.0 / u;
		double disc = std::exp(-r * dt);
		double p = (std::exp((r - dividend_yield) * dt) - d) / (u - d);
		if (p < 0.0) p = 0.0;
		if (p > 1.0) p = 1.0;

		// Terminal payoff
		for (unsigned int j = 0; j <= depth; ++j) {
			double spot = S0 * std::pow(u, static_cast<double>(j)) * std::pow(d, static_cast<double>(depth - j));
			depth_values[j] = exercise_profit_calculator(strike_price, spot);
		}

		// Backward induction with early exercise
		for (int i = static_cast<int>(depth) - 1; i >= 0; --i) {
			for (unsigned int j = 0; j <= static_cast<unsigned int>(i); ++j) {
				double continuation = disc * (p * depth_values[j + 1] + (1.0 - p) * depth_values[j]);
				double spot = S0 * std::pow(u, static_cast<double>(j)) * std::pow(d, static_cast<double>(i - j));
				double exercise = exercise_profit_calculator(strike_price, spot);
				depth_values[j] = std::max(exercise, continuation);
			}
		}

		double ret = depth_values[0];
		return ret;
	}

	std::vector<double> price_vanilla_option_european_induction_call(
		double S0, double r,
		std::vector<double> &volatility_range, double strike_price, double dividend_yield,
		double expiration_time)
	{
		std::vector<double> prices(volatility_range.size(), 0.0);

		size_t volN = volatility_range.size();
		if (volN == 0) return prices;

		// Use Black-Scholes analytic formula
		// Volatility in inner loop for cache efficiency and sequential memory access.
		double call_tmp = 0.0;
		double put_tmp = 0.0;
		for (size_t j = 0; j < volN; ++j) {
			price_vanilla_option_european_bs(S0, r, volatility_range[j], strike_price, dividend_yield, expiration_time, &call_tmp, &put_tmp);
			prices[j] = call_tmp;
		}

		return prices;
	}

	std::vector<double> price_vanilla_option_european_induction_call(
		double S0, double r,
		std::vector<double> &volatility_range, std::vector<double> &strike_price_range, double dividend_yield,
		double expiration_time)
	{
		std::vector<double> prices(volatility_range.size() * strike_price_range.size(), 0.0);

		size_t volN = volatility_range.size();
		size_t strikeN = strike_price_range.size();
		if (volN == 0 || strikeN == 0) return prices;

		// Computationally efficient with volatility in inner loop.
		// i is the strike index (outer/row) and j is the volatility index (inner/column).

		double call_tmp = 0.0;
		double put_tmp = 0.0;

		// Computationally Efficient: Strike in outer loop

		for (size_t i = 0; i < strikeN; ++i) {
			double strike = strike_price_range[i];
			for (size_t j = 0; j < volN; ++j) {
				size_t idx = i * volN + j;
				price_vanilla_option_european_bs(S0, r, volatility_range[j], strike, dividend_yield, expiration_time, &call_tmp, &put_tmp);
				prices[idx] = call_tmp;
			}
		}

		// High computational cost with strike in inner loop
		// Uncomment the following loop code and comment the above loop and generate the benchmark results
		
		// for (size_t j = 0; j < volN; ++j) {
		// 	double vol = volatility_range[j];
		// 	for (size_t i = 0; i < strikeN; ++i) {
		// 		size_t idx = j * strikeN + i;  // Non-sequential memory access (stride = strikeN)
		// 		price_vanilla_option_european_bs(S0, r, vol, strike_price_range[i], dividend_yield, expiration_time, &call_tmp, &put_tmp);
		// 		prices[idx] = call_tmp;
		// 	}
		// }

		return prices;
	}

	double price_vanilla_option_european_recursion_call(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time)
	{
		return price_vanilla_option_european_recursion(0, 0,
													   depth, S0, r,
													   volatility, strike_price, dividend_yield,
													   expiration_time, call_exercise_profit);
	}

	double price_vanilla_option_european_recursion_put(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time)
	{
		return price_vanilla_option_european_recursion(0, 0,
													   depth, S0, r,
													   volatility, strike_price, dividend_yield,
													   expiration_time, put_exercise_profit);
	}

	double price_vanilla_option_american_recursion_call(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time)
	{
		return price_vanilla_option_american_recursion(0, 0,
													   depth, S0, r,
													   volatility, strike_price, dividend_yield,
													   expiration_time, call_exercise_profit);
	}

	double price_vanilla_option_american_recursion_put(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time)
	{
		return price_vanilla_option_american_recursion(0, 0,
													   depth, S0, r,
													   volatility, strike_price, dividend_yield,
													   expiration_time, put_exercise_profit);
	}

	double price_vanilla_option_european_induction_call(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time)
	{
		return price_vanilla_option_european_induction(
			depth, S0, r,
			volatility, strike_price, dividend_yield,
			expiration_time, call_exercise_profit);
	}

	double price_vanilla_option_european_induction_put(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time)
	{
		return price_vanilla_option_european_induction(
			depth, S0, r,
			volatility, strike_price, dividend_yield,
			expiration_time, put_exercise_profit);
	}

	double price_vanilla_option_american_induction_call(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time)
	{
		return price_vanilla_option_american_induction(
			depth, S0, r,
			volatility, strike_price, dividend_yield,
			expiration_time, call_exercise_profit);
	}

	double price_vanilla_option_american_induction_put(
		unsigned int depth, double S0, double r,
		double volatility, double strike_price, double dividend_yield,
		double expiration_time)
	{
		return price_vanilla_option_american_induction(
			depth, S0, r,
			volatility, strike_price, dividend_yield,
			expiration_time, put_exercise_profit);
	}

} // namespace option_pricing