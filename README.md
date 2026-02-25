# Vanilla Options Pricing

This is an attempt to price Vanilla Options using CRR Induction method and Black Scholes method.

## Executables

The following executables are built in this project and available to run from the CMake tab:

- `benchmark_option_pricing_functions`: Runs the benchmarks you have implemented in `tests/benchmark_option_pricing_functions.cpp`
- `generate_convergence_output`: Writes the convergence output data printed in `src/option_pricing_convergence.cpp` to the file `convergence_output/output.csv`
- `my_program`: Runs the program implemented in `src/main.cpp`
- `option_pricing_convergence`: Runs the program implemented in `src/option_pricing_convergence.cpp` printing out the convergence data to the terminal.
- `test_exercise_price_calculator`: Runs the tests implemented in `tests/test_exercise_price_calculator.cpp` (also runs from the testing tab)
- `test_option_pricing_functions`: Runs the tests implemented in `tests/test_option_pricing_functions.cpp` (also runs from the testing tab)

## Key formulas

- Time step: Δt = T/n
- Up factor: u = exp(σ√Δt)
- Down factor: d = 1/u
- Risk-neutral probability: p = (exp((r-q)Δt) - d)/(u - d)
- Terminal values: S₀ * u^(2j-n) for j ∈ [0,n]

