// <windows.h> defines function-like min and max macros unless NOMINMAX is
// defined. The headers must still compile when it is included first (#560).
// This file is excluded from the precompiled header in CMakeLists.txt.
#if defined(_WIN32)
#undef NOMINMAX
#include <windows.h>
#if !defined(min) || !defined(max)
#error "expected <windows.h> to define the min and max macros"
#endif
#endif

#include <cstdint>
#include <rfl.hpp>
#include <rfl/json.hpp>
#include <string>
#include <vector>

#include "write_and_read.hpp"

namespace test_windows_h {

using Name = rfl::Literal<"Homer", "Marge">;

struct Person {
  Name first_name;
  std::int8_t age;
  rfl::Variant<std::string, int> note;
  std::vector<int> numbers;
};

TEST(json, test_windows_h) {
  const auto homer = Person{.first_name = Name::make<"Homer">(),
                            .age = 45,
                            .note = 42,
                            .numbers = {1, 2, 3}};

  write_and_read(
      homer, R"({"first_name":"Homer","age":45,"note":42,"numbers":[1,2,3]})");

  const auto res = rfl::json::read<Person>(
      R"({"first_name":"Homer","age":300,"note":"x","numbers":[]})");
  EXPECT_FALSE(res);
}

}  // namespace test_windows_h
