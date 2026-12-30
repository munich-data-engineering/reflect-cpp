#include <gtest/gtest.h>

#include <limits>
#include <rfl.hpp>
#include <rfl/env.hpp>
#include <string>

#include "write_and_read.hpp"

namespace test_float_precision {

struct Settings {
  double tolerance;
  double rate;
  double limit;
  float weight;
};

TEST(env, test_float_precision) {
  const auto settings = Settings{.tolerance = 1e-7,
                                 .rate = 1.23456789,
                                 .limit = std::numeric_limits<double>::max(),
                                 .weight = 1e-7f};

  write_and_read(settings, []() {
    ASSERT_EQ(std::getenv("TOLERANCE"), std::string("1.0e-07"));
    ASSERT_EQ(std::getenv("RATE"), std::string("1.23456789"));
  });
}

}  // namespace test_float_precision
