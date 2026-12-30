#include <gtest/gtest.h>
#include <rfl.hpp>
#include <string>

namespace test_patterns {

TEST(json, test_hex_color) {
  EXPECT_TRUE(rfl::HexColor::from_value("#fff"));
  EXPECT_TRUE(rfl::HexColor::from_value("#1A2b3C"));
  EXPECT_FALSE(rfl::HexColor::from_value("#ffff"));
  EXPECT_FALSE(rfl::HexColor::from_value("fff"));
}

TEST(json, test_ipv4) {
  EXPECT_TRUE(rfl::IPv4::from_value("0.0.0.0"));
  EXPECT_TRUE(rfl::IPv4::from_value("127.0.0.1"));
  EXPECT_TRUE(rfl::IPv4::from_value("192.168.1.1"));
  EXPECT_TRUE(rfl::IPv4::from_value("255.255.255.255"));
  EXPECT_FALSE(rfl::IPv4::from_value("256.1.1.1"));
  EXPECT_FALSE(rfl::IPv4::from_value("1.2.3"));
  EXPECT_FALSE(rfl::IPv4::from_value("01.2.3.4"));
  EXPECT_FALSE(rfl::IPv4::from_value("1.2.3.4.5"));
}

TEST(json, test_mac_address) {
  EXPECT_TRUE(rfl::MACAddress::from_value("00:1A:2B:3C:4D:5E"));
  EXPECT_FALSE(rfl::MACAddress::from_value("00:1A:2B:3C:4D"));
  EXPECT_FALSE(rfl::MACAddress::from_value("GG:1A:2B:3C:4D:5E"));
  EXPECT_FALSE(rfl::MACAddress::from_value("aa-bb-cc-dd-ee-ff"));
}

TEST(json, test_slug) {
  EXPECT_TRUE(rfl::Slug::from_value("hello"));
  EXPECT_TRUE(rfl::Slug::from_value("hello-world"));
  EXPECT_TRUE(rfl::Slug::from_value("a1-b2"));
  EXPECT_FALSE(rfl::Slug::from_value("Hello"));
  EXPECT_FALSE(rfl::Slug::from_value("-hello"));
  EXPECT_FALSE(rfl::Slug::from_value("hello-"));
  EXPECT_FALSE(rfl::Slug::from_value("hello--world"));
  EXPECT_FALSE(rfl::Slug::from_value("hello_world"));
}

TEST(json, test_uuid_v5_to_v8) {
  EXPECT_TRUE(rfl::UUIDv5::from_value("f23b2a1d-b1a6-5e0d-af1b-8f0d912e255a"));
  EXPECT_FALSE(rfl::UUIDv5::from_value("f23b2a1d-b1a6-4e0d-af1b-8f0d912e255a"));
  EXPECT_TRUE(rfl::UUIDv6::from_value("f23b2a1d-b1a6-6e0d-af1b-8f0d912e255a"));
  EXPECT_TRUE(rfl::UUIDv7::from_value("f23b2a1d-b1a6-7e0d-af1b-8f0d912e255a"));
  EXPECT_TRUE(rfl::UUIDv8::from_value("f23b2a1d-b1a6-8e0d-af1b-8f0d912e255a"));
}

}  // namespace test_patterns
