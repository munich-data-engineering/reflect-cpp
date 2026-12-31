#include <gtest/gtest.h>

#include <cassert>
#include <filesystem>
#include <iostream>
#include <rfl.hpp>
#include <rfl/json.hpp>
#include <string>
#include <string_view>
#include <vector>

namespace test_save_load {

using Age = rfl::Validator<unsigned int,
                           rfl::AllOf<rfl::Minimum<0>, rfl::Maximum<130>>>;

struct Person {
  rfl::Rename<"firstName", std::string> first_name;
  rfl::Rename<"lastName", std::string> last_name;
  rfl::Timestamp<"%Y-%m-%d"> birthday;
  Age age;
  rfl::Email email;
  std::vector<Person> children;
};

TEST(json, test_save_load) {
  const auto bart = Person{.first_name = "Bart",
                           .last_name = "Simpson",
                           .birthday = "1987-04-19",
                           .age = 10,
                           .email = "bart@simpson.com",
                           .children = std::vector<Person>()};

  const auto lisa = Person{.first_name = "Lisa",
                           .last_name = "Simpson",
                           .birthday = "1987-04-19",
                           .age = 8,
                           .email = "lisa@simpson.com"};

  const auto maggie = Person{.first_name = "Maggie",
                             .last_name = "Simpson",
                             .birthday = "1987-04-19",
                             .age = 0,
                             .email = "maggie@simpson.com"};

  const auto homer1 =
      Person{.first_name = "Homer",
             .last_name = "Simpson",
             .birthday = "1987-04-19",
             .age = 45,
             .email = "homer@simpson.com",
             .children = std::vector<Person>({bart, lisa, maggie})};

  rfl::json::save("homer.json", homer1).value();

  const auto homer2 = rfl::json::load<Person>("homer.json").value();

  const auto string1 = rfl::json::write(homer1);
  const auto string2 = rfl::json::write(homer2);

  EXPECT_EQ(string1, string2)
      << "Test failed. Content was not identical." << std::endl
      << std::endl;
}

TEST(json, test_save_load_filepath) {
  const auto homer = Person{.first_name = "Homer",
                            .last_name = "Simpson",
                            .birthday = "1987-04-19",
                            .age = 45,
                            .email = "homer@simpson.com"};
  const auto expected = rfl::json::write(homer);

  const auto path = std::filesystem::path(u8"homer_中文_café.json");
  rfl::json::save(path, homer).value();
  EXPECT_EQ(rfl::json::write(rfl::json::load<Person>(path).value()), expected);

  const std::string fname = "homer_filepath.json";
  rfl::json::save(fname, homer).value();
  EXPECT_EQ(rfl::json::write(rfl::json::load<Person>(fname).value()), expected);
  EXPECT_EQ(rfl::json::write(
                rfl::json::load<Person>(std::string_view(fname)).value()),
            expected);
}
}  // namespace test_save_load
