#include <gtest/gtest.h>

#include <optional>
#include <rfl.hpp>
#include <rfl/toml.hpp>
#include <string>
#include <string_view>
#include <toml++/toml.hpp>
#include <vector>

#include "write_and_read.hpp"

namespace test_date_time {

struct Period {
  toml::time start;
  toml::time end;
};

struct Event {
  std::string name;
  toml::date day;
  toml::time start;
  toml::date_time local_date_time;
  toml::date_time offset_date_time;
  std::optional<toml::time> optional_time;
  std::vector<Period> periods;
};

struct DateTimeOnly {
  toml::date_time value;
};

TEST(toml, test_date_time) {
  const auto event = Event{
      .name = "Bart's birthday",
      .day = toml::date{1987, 4, 19},
      .start = toml::time{8, 30, 0},
      .local_date_time =
          toml::date_time{toml::date{1987, 4, 19}, toml::time{8, 30, 15}},
      .offset_date_time = toml::date_time{toml::date{1987, 4, 19},
                                          toml::time{8, 30, 15, 500000000},
                                          toml::time_offset{8, 0}},
      .optional_time = toml::time{23, 59, 59},
      .periods = {
          Period{.start = toml::time{9, 0, 0}, .end = toml::time{11, 30, 0}},
          Period{.start = toml::time{13, 30, 0}, .end = toml::time{15, 0, 0}}}};

  write_and_read(event);
}

TEST(toml, test_date_time_written_as_native_toml_values) {
  const auto period =
      Period{.start = toml::time{8, 30, 0}, .end = toml::time{10, 15, 0}};

  const auto serialized = rfl::toml::write(period);

  const auto table = toml::parse(serialized);
  EXPECT_TRUE(table["start"].is_time());
  EXPECT_TRUE(table["end"].is_time());
}

TEST(toml, test_date_time_read_native_toml_values) {
  const std::string_view toml_string = R"(
name = "Bart's birthday"
day = 1987-04-19
start = 08:30:00
local_date_time = 1987-04-19T08:30:15
offset_date_time = 1987-04-19T08:30:15.5+08:00
periods = [
  { start = 09:00:00, end = 11:30:00 },
  { start = 13:30:00, end = 15:00:00 },
]
)";

  const auto res = rfl::toml::read<Event>(toml_string);
  ASSERT_TRUE(res) << res.error().what();

  const auto& event = res.value();
  EXPECT_EQ(event.day, (toml::date{1987, 4, 19}));
  EXPECT_EQ(event.start, (toml::time{8, 30, 0}));
  EXPECT_EQ(event.local_date_time,
            (toml::date_time{toml::date{1987, 4, 19}, toml::time{8, 30, 15}}));
  EXPECT_TRUE(event.local_date_time.is_local());
  EXPECT_FALSE(event.offset_date_time.is_local());
  EXPECT_EQ(event.offset_date_time,
            (toml::date_time{toml::date{1987, 4, 19},
                             toml::time{8, 30, 15, 500000000},
                             toml::time_offset{8, 0}}));
  EXPECT_FALSE(event.optional_time);
  ASSERT_EQ(event.periods.size(), 2U);
  EXPECT_EQ(event.periods[1].end, (toml::time{15, 0, 0}));
}

TEST(toml, test_date_time_rejects_strings) {
  const auto res = rfl::toml::read<Period>(R"(
start = "08:30:00"
end = 10:15:00
)");
  EXPECT_FALSE(res);
}

TEST(toml, test_date_time_rejects_other_date_time_kinds) {
  // A date is not a time, and a time is not a date-time.
  EXPECT_FALSE(rfl::toml::read<Period>(R"(
start = 1987-04-19
end = 10:15:00
)"));

  EXPECT_FALSE(rfl::toml::read<DateTimeOnly>("value = 08:30:00"));
  EXPECT_FALSE(rfl::toml::read<DateTimeOnly>("value = 1987-04-19"));
}

TEST(toml, test_null_node_returns_error) {
  toml::table table;
  const auto node = table["missing"].node();
  ASSERT_EQ(node, nullptr);

  EXPECT_FALSE(rfl::toml::read<toml::date>(node));
  EXPECT_FALSE(rfl::toml::read<std::string>(node));
  EXPECT_FALSE(rfl::toml::read<int>(node));
}

}  // namespace test_date_time
