#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "option_pricing_functions.h"

using namespace option_pricing;

TEST_CASE("test call option calculator", "[tests]")
{
    REQUIRE(call_exercise_profit(100, 110) == 10);
    REQUIRE(call_exercise_profit(100, 90) == 0);
    REQUIRE(call_exercise_profit(100, 100) == 0);
}

TEST_CASE("test put option calculator", "[tests]")
{
    REQUIRE(put_exercise_profit(100, 110) == 0);
    REQUIRE(put_exercise_profit(100, 90) == 10);
    REQUIRE(put_exercise_profit(100, 100) == 0);
}
