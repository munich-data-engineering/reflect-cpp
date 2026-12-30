#ifndef RFL_PATTERNS_HPP_
#define RFL_PATTERNS_HPP_

#include "Pattern.hpp"
#include "Validator.hpp"

namespace rfl {

/// This pattern only matches alphanumeric characters.
using AlphaNumeric = Pattern<R"(^[a-zA-Z0-9]*$)", "AlphaNumeric">;

/// This pattern will match valid Base64 encoded strings with or without
/// padding.
using Base64Encoded = Pattern<R"(^[A-Za-z0-9+/]*(={0,2})?$)", "Base64Encoded">;

/// This pattern will match email addresses.
using Email =
    Pattern<R"(^[a-zA-Z0-9._%+\-]+@[a-zA-Z0-9.\-]+\.[a-zA-Z]{2,}$)", "Email">;

/// This pattern matches hexadecimal colour codes with a leading #, either
/// three or six hexadecimal digits.
using HexColor = Pattern<R"(^#([0-9a-fA-F]{3}|[0-9a-fA-F]{6})$)", "HexColor">;

/// This pattern matches IPv4 addresses in dotted-decimal notation.
using IPv4 = Pattern<
    R"(^((25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])\.){3}(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])$)",
    "IPv4">;

/// This pattern matches colon-separated MAC addresses.
using MACAddress = Pattern<
    R"(^([0-9a-fA-F]{2}:){5}[0-9a-fA-F]{2}$)", "MACAddress">;

/// This pattern matches URL-friendly slugs made of lowercase letters, digits
/// and single hyphens.
using Slug = Pattern<R"(^[a-z0-9]+(-[a-z0-9]+)*$)", "Slug">;

using UUIDv1 = Pattern<
    R"(^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-1[0-9a-fA-F]{3}-[89abAB][0-9a-fA-F]{3}-[0-9a-fA-F]{12}$)",
    "UUIDv1">;

using UUIDv2 = Pattern<
    R"(^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-2[0-9a-fA-F]{3}-[89abAB][0-9a-fA-F]{3}-[0-9a-fA-F]{12}$)",
    "UUIDv2">;

using UUIDv3 = Pattern<
    R"(^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-3[0-9a-fA-F]{3}-[89abAB][0-9a-fA-F]{3}-[0-9a-fA-F]{12}$)",
    "UUIDv3">;

using UUIDv4 = Pattern<
    R"(^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-4[0-9a-fA-F]{3}-[89abAB][0-9a-fA-F]{3}-[0-9a-fA-F]{12}$)",
    "UUIDv4">;

using UUIDv5 = Pattern<
    R"(^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-5[0-9a-fA-F]{3}-[89abAB][0-9a-fA-F]{3}-[0-9a-fA-F]{12}$)",
    "UUIDv5">;

using UUIDv6 = Pattern<
    R"(^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-6[0-9a-fA-F]{3}-[89abAB][0-9a-fA-F]{3}-[0-9a-fA-F]{12}$)",
    "UUIDv6">;

using UUIDv7 = Pattern<
    R"(^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-7[0-9a-fA-F]{3}-[89abAB][0-9a-fA-F]{3}-[0-9a-fA-F]{12}$)",
    "UUIDv7">;

using UUIDv8 = Pattern<
    R"(^[0-9a-fA-F]{8}-[0-9a-fA-F]{4}-8[0-9a-fA-F]{3}-[89abAB][0-9a-fA-F]{3}-[0-9a-fA-F]{12}$)",
    "UUIDv8">;

}  // namespace rfl

#endif
