#include <gtest/gtest.h>

#include <rfl.hpp>
#include <rfl/yaml.hpp>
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
