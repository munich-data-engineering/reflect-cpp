#include <cmath>
#include <limits>
#include <rfl.hpp>
#include <rfl/yaml.hpp>
#include <string>
#include <vector>

#include "write_and_read.hpp"

namespace test_float_precision {

struct Numbers {
  std::vector<double> doubles;
  std::vector<float> floats;
};

TEST(yaml, test_float_precision) {
  const auto numbers = Numbers{
      .doubles = {1e-7, -2.5e-12, 0.1 + 0.2, 3.141592653589793, 1e22, 1e300,
                  std::numeric_limits<double>::min(),
                  std::numeric_limits<double>::max(),
                  std::numeric_limits<double>::infinity(),
                  -std::numeric_limits<double>::infinity()},
      .floats = {1e-7f, 0.1f, 16777.217f, std::numeric_limits<float>::min(),
                 std::numeric_limits<float>::max()}};

  write_and_read(numbers);

  const auto res = rfl::yaml::read<Numbers>(rfl::yaml::write(numbers)).value();
  EXPECT_EQ(res.doubles, numbers.doubles);
  EXPECT_EQ(res.floats, numbers.floats);
}

TEST(yaml, test_float_precision_nan) {
  const auto yaml_str =
      rfl::yaml::write(std::numeric_limits<double>::quiet_NaN());
  EXPECT_EQ(yaml_str, ".nan");
  EXPECT_TRUE(std::isnan(rfl::yaml::read<double>(yaml_str).value()));
}

TEST(yaml, test_float_precision_format) {
  EXPECT_EQ(rfl::yaml::write(1.5), "1.500000");
  EXPECT_EQ(rfl::yaml::write(1.23456789), "1.23456789");
  EXPECT_EQ(rfl::yaml::write(1e-7), "1.0e-07");
}

}  // namespace test_float_precision
