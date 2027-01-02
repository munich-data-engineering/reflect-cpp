#include <cstdint>
#include <rfl.hpp>
#include <rfl/json.hpp>

#include "write_and_read.hpp"

namespace test_integers {

TEST(json, test_narrow_integer_bounds) {
  struct NarrowIntegers {
    int16_t signed_value;
    uint16_t unsigned_value;
  };

  write_and_read(NarrowIntegers{.signed_value = INT16_MIN,
                                .unsigned_value = UINT16_MAX},
                 R"({"signed_value":-32768,"unsigned_value":65535})");
  EXPECT_FALSE(rfl::json::read<NarrowIntegers>(
      R"({"signed_value":32768,"unsigned_value":1})"));
  EXPECT_FALSE(rfl::json::read<NarrowIntegers>(
      R"({"signed_value":-32769,"unsigned_value":1})"));
  EXPECT_FALSE(rfl::json::read<NarrowIntegers>(
      R"({"signed_value":0,"unsigned_value":100200})"));
}

TEST(json, test_signed_integers_above_int64_max) {
  struct SignedIntegers {
    int16_t i16;
    int64_t i64;
  };

  // Values above INT64_MAX must not wrap around to negative numbers.
  EXPECT_FALSE(rfl::json::read<SignedIntegers>(
      R"({"i16":18446744073709551615,"i64":0})"));
  EXPECT_FALSE(rfl::json::read<SignedIntegers>(
      R"({"i16":0,"i64":9223372036854775808})"));
  EXPECT_FALSE(rfl::json::read<SignedIntegers>(
      R"({"i16":0,"i64":18446744073709551615})"));
}

TEST(json, test_integers) {

  struct Integers {
      int i32;
      unsigned int u32;
      long long i64;
      unsigned long long u64;
  };

  write_and_read(Integers{.i32 = INT32_MAX, .u32 = UINT32_MAX, .i64 = INT64_MAX, .u64 = UINT64_MAX}, R"({"i32":2147483647,"u32":4294967295,"i64":9223372036854775807,"u64":18446744073709551615})");
  write_and_read(Integers{.i32 = INT32_MIN, .u32 = 0, .i64 = INT64_MIN, .u64 = 0}, R"({"i32":-2147483648,"u32":0,"i64":-9223372036854775808,"u64":0})");
}

}  // namespace test_integers
