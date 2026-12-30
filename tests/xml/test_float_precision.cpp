#include <limits>
#include <rfl.hpp>
#include <rfl/xml.hpp>
#include <string>
#include <vector>

#include "write_and_read.hpp"

namespace test_float_precision {

struct Numbers {
  rfl::Attribute<double> scale;
  std::vector<double> doubles;
  std::vector<float> floats;
};

TEST(xml, test_float_precision) {
  const auto numbers = Numbers{
      .scale = 1e-7,
      .doubles = {-2.5e-12, 0.1 + 0.2, 3.141592653589793, 1e22, 1e300,
                  std::numeric_limits<double>::min(),
                  std::numeric_limits<double>::max()},
      .floats = {1e-7f, 0.1f, 16777.217f, std::numeric_limits<float>::min(),
                 std::numeric_limits<float>::max()}};

  write_and_read(numbers);

  const auto res = rfl::xml::read<Numbers>(rfl::xml::write(numbers)).value();
  EXPECT_EQ(res.scale.get(), numbers.scale.get());
  EXPECT_EQ(res.doubles, numbers.doubles);
  EXPECT_EQ(res.floats, numbers.floats);
}

}  // namespace test_float_precision
