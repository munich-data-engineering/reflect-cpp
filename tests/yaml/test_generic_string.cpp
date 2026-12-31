#include <gtest/gtest.h>

#include <ios>
#include <locale>
#include <rfl.hpp>
#include <rfl/yaml.hpp>
#include <sstream>
#include <string>
#include <vector>

namespace test_generic_string {

struct Text {
  std::string a;
};

TEST(yaml, generic_string_roundtrip) {
  for (const std::string value : {"On", "false", "1234", "-12", "1.25", "1e3",
                                  ".inf", "null", "~", "0xFF", "", "hello"}) {
    SCOPED_TRACE(value);
    const auto original = rfl::Generic(value);
    const auto encoded = rfl::yaml::write(original);
    const auto decoded = rfl::yaml::read<rfl::Generic>(encoded).value();
    const auto str = decoded.to_string();
    ASSERT_TRUE(str.has_value());
    EXPECT_EQ(str.value(), value);

    // Serialization of statically typed string fields must also retain their
    // string type when the document is read as a Generic.
    const auto generic =
        rfl::yaml::read<rfl::Generic>(rfl::yaml::write(Text{value})).value();
    EXPECT_EQ(rfl::from_generic<Text>(generic).value().a, value);
  }
}

TEST(yaml, generic_string_scalar_candidates) {
  for (const std::string value : {"Y",
                                  "n",
                                  "YES",
                                  "No",
                                  "True",
                                  "FALSE",
                                  "on",
                                  "OFF",
                                  "0",
                                  "+0",
                                  "-0",
                                  "01",
                                  "0xFF",
                                  "1e+3",
                                  "1E-3",
                                  "1.",
                                  ".5",
                                  "+.Inf",
                                  "-.INF",
                                  ".NaN",
                                  "inf",
                                  "infinity",
                                  "nan",
                                  "nan(payload)",
                                  "INF ",
                                  "NaN ",
                                  "9223372036854775807",
                                  "-9223372036854775808",
                                  "18446744073709551616",
                                  "1234 ",
                                  " 1234",
                                  "fAlSe"}) {
    SCOPED_TRACE(value);
    const auto encoded = rfl::yaml::write(rfl::Generic(value));
    const auto decoded = rfl::yaml::read<rfl::Generic>(encoded).value();
    ASSERT_TRUE(decoded.to_string());
    EXPECT_EQ(decoded.to_string().value(), value);
  }
}

TEST(yaml, generic_ordinary_string_style) {
  for (const std::string value :
       {"hello", "name", "tree", "file", "today", "north", "info", "falsehood",
        "ordinary text"}) {
    SCOPED_TRACE(value);
    EXPECT_EQ(rfl::yaml::write(rfl::Generic(value)), value);
  }
}

// Use an explicit extraction facet so the non-numeric prefix is accepted
// consistently across standard library implementations.
struct ColonPrefixedNumber : std::num_get<char> {
  iter_type do_get(iter_type in, iter_type end, std::ios_base& stream,
                   std::ios_base::iostate& err, double& value) const override {
    if (in != end && *in == ':') {
      ++in;
    }
    return std::num_get<char>::do_get(in, end, stream, err, value);
  }
};

TEST(yaml, generic_string_custom_numeric_locale) {
  struct RestoreLocale {
    std::locale previous;
    ~RestoreLocale() { std::locale::global(previous); }
  } restore;
  const std::string value = ":5";
  double numeric_value;
  std::locale::global(std::locale::classic());
  ASSERT_FALSE(YAML::convert<double>::decode(YAML::Node(value), numeric_value));
  std::locale::global(
      std::locale(std::locale::classic(), new ColonPrefixedNumber));

  std::istringstream stream(value);
  ASSERT_TRUE(static_cast<bool>(stream >> numeric_value));
  EXPECT_DOUBLE_EQ(numeric_value, 5.0);

  // yaml-cpp 0.8 uses the global locale; 0.9 uses the classic locale.
  const bool decodes_as_number =
      YAML::convert<double>::decode(YAML::Node(value), numeric_value);
  if (decodes_as_number) {
    EXPECT_DOUBLE_EQ(numeric_value, 5.0);
  }

  const auto encoded = rfl::yaml::write(rfl::Generic(value));
  EXPECT_EQ(encoded, decodes_as_number ? "\":5\"" : value);
  const auto decoded = rfl::yaml::read<rfl::Generic>(encoded).value();
  ASSERT_TRUE(decoded.to_string());
  EXPECT_EQ(decoded.to_string().value(), value);
}

TEST(yaml, generic_tags_and_plain_scalars) {
  const std::string yaml =
      R"(values: ['On', "1234", !!str 1.25, true, 1234, 1.25, null, 'null', !!str null, '~', ! 1234, On]
folded: >-
  On)";
  const auto generic = rfl::yaml::read<rfl::Generic>(yaml).value();
  const auto values =
      generic.to_object().value().get("values").value().to_array().value();
  ASSERT_EQ(values.size(), 12u);
  EXPECT_EQ(values[0].to_string().value(), "On");
  EXPECT_EQ(values[1].to_string().value(), "1234");
  EXPECT_EQ(values[2].to_string().value(), "1.25");
  EXPECT_TRUE(values[3].to_bool().value());
  EXPECT_EQ(values[4].to_int().value(), 1234);
  EXPECT_EQ(values[5].to_double().value(), 1.25);
  EXPECT_TRUE(values[6].is_null());
  EXPECT_EQ(values[7].to_string().value(), "null");
  EXPECT_EQ(values[8].to_string().value(), "null");
  EXPECT_EQ(values[9].to_string().value(), "~");
  EXPECT_EQ(values[10].to_string().value(), "1234");
  EXPECT_TRUE(values[11].to_bool().value());
  EXPECT_EQ(
      generic.to_object().value().get("folded").value().to_string().value(),
      "On");

  // An explicitly typed read retains yaml-cpp's existing conversion behavior.
  EXPECT_EQ(rfl::yaml::read<int>(std::string("'1234'")).value(), 1234);
}

TEST(yaml, generic_undefined_node_is_null) {
  const auto node = YAML::Load("{}");
  const auto input = rfl::yaml::Reader::InputVarType(node["missing"]);
  EXPECT_TRUE(rfl::yaml::read<rfl::Generic>(input, "{}").value().is_null());
}

TEST(yaml, generic_literal_string_roundtrip) {
  const auto encoded = rfl::yaml::write(rfl::Generic(std::string("On")),
                                        rfl::yaml::Writer::string_all_literal);
  EXPECT_EQ(rfl::yaml::read<rfl::Generic>(encoded).value().to_string().value(),
            "On");
}

}  // namespace test_generic_string
