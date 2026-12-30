#ifndef RFL_INTERNAL_FLOAT_TO_STRING_HPP_
#define RFL_INTERNAL_FLOAT_TO_STRING_HPP_

#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <string>
#include <type_traits>

namespace rfl::internal {

/// Parses a string to a floating point value, using the same rounding as the
/// type itself.
template <class T>
  requires(std::is_floating_point_v<T>)
T string_to_float(const std::string& _str) {
  if constexpr (std::same_as<T, float>) {
    return std::strtof(_str.c_str(), nullptr);
  } else if constexpr (std::same_as<T, double>) {
    return std::strtod(_str.c_str(), nullptr);
  } else {
    return std::strtold(_str.c_str(), nullptr);
  }
}

/// Formats a floating point value, either in the fixed notation or in the
/// shorter of the fixed and the scientific notation.
template <class T>
  requires(std::is_floating_point_v<T>)
std::string format_float(const T _val, const int _precision,
                         const bool _fixed) {
  const auto format = [&](char* _buffer, const size_t _size) {
    return static_cast<size_t>(
        std::snprintf(_buffer, _size, _fixed ? "%.*Lf" : "%.*Lg", _precision,
                      static_cast<long double>(_val)));
  };
  std::array<char, 64> buffer{};
  const auto size = format(buffer.data(), buffer.size());
  if (size < buffer.size()) {
    return std::string(buffer.data(), size);
  }
  std::string str(size, '\0');
  format(str.data(), size + 1);
  return str;
}

/// Converts a floating point value to a string that can be read back without
/// losing precision. Writes six digits after the decimal point, unless more are
/// needed. We cannot use std::to_string, because its format depends on the C++
/// standard: As of C++-26, 10.0 becomes "10", which looks like an integer.
/// @tparam T The floating point type
/// @param _val The value to convert
/// @return The string representation of the value
template <class T>
  requires(std::is_floating_point_v<T>)
std::string float_to_string(const T _val) {
  auto str = format_float(_val, 6, true);

  // Subnormal numbers are not supported by all of the readers.
  if (!std::isnormal(_val) || string_to_float<T>(str) == _val) {
    return str;
  }

  for (int precision = std::numeric_limits<T>::digits10;
       precision <= std::numeric_limits<T>::max_digits10; ++precision) {
    str = format_float(_val, precision, false);
    if (string_to_float<T>(str) == _val) {
      break;
    }
  }

  // Some YAML parsers only recognize 1.0e-07 as a number, but not 1e-07.
  const auto exponent = str.find('e');
  if (exponent != std::string::npos &&
      str.find_first_not_of("-0123456789") == exponent) {
    str.insert(exponent, ".0");
  }

  return str;
}

}  // namespace rfl::internal

#endif
