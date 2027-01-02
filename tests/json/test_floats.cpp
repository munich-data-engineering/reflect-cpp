#include <limits>
#include <rfl.hpp>
#include <rfl/json.hpp>

#include "write_and_read.hpp"

namespace test_floats {

TEST(json, test_float_bounds) {
  struct Floats {
    float f;
    double d;
  };

  write_and_read(Floats{.f = 0.5f, .d = 2.5}, R"({"f":0.5,"d":2.5})");

  // A float cannot hold these values; reading them used to give an infinity,
  // which rfl::json::write then refused to write.
  EXPECT_FALSE(rfl::json::read<Floats>(R"({"f":1e300,"d":0.0})"));
  EXPECT_FALSE(rfl::json::read<Floats>(R"({"f":-1e39,"d":0.0})"));
  EXPECT_FALSE(rfl::json::read<Floats>(R"({"f":3.4028236e38,"d":0.0})"));

  // The shortest text for the largest float is slightly above it as a double,
  // but still rounds to it.
  const auto max = rfl::json::read<Floats>(R"({"f":3.4028235e38,"d":0.0})");
  ASSERT_TRUE(max);
  EXPECT_EQ(max.value().f, std::numeric_limits<float>::max());
  const auto min = rfl::json::read<Floats>(R"({"f":-3.4028235e38,"d":0.0})");
  ASSERT_TRUE(min);
  EXPECT_EQ(min.value().f, std::numeric_limits<float>::lowest());
}

}  // namespace test_floats
