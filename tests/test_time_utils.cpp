#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include "time_utils.hpp"

#include <array>
#include <string>

TEST_CASE("get_current_time returns non-empty string for valid timezone", "[time_utils]") {
    const auto result = get_current_time("America/New_York");
    REQUIRE_FALSE(result.empty());
}

TEST_CASE("get_current_time works for all application timezones", "[time_utils]") {
    constexpr std::array timezones{
        "America/Los_Angeles",
        "America/Vancouver",
        "America/Chicago",
        "America/New_York",
        "Europe/London",
        "Europe/Rome",
        "Asia/Shanghai",
        "Australia/Melbourne",
    };

    for (const auto* tz : timezones) {
        INFO("Testing timezone: " << tz);
        const auto result = get_current_time(tz);
        REQUIRE_FALSE(result.empty());
    }
}

TEST_CASE("get_current_time result contains expected date-time format", "[time_utils]") {
    const auto result = get_current_time("UTC");
    // Expect format: "YYYY-MM-DD HH:MM:SS TZ"
    // Minimum length: "0000-00-00 00:00:00 A" = 21 chars
    REQUIRE(result.size() >= 21);

    // Check structural separators at expected positions
    REQUIRE(result[4]  == '-');
    REQUIRE(result[7]  == '-');
    REQUIRE(result[10] == ' ');
    REQUIRE(result[13] == ':');
    REQUIRE(result[16] == ':');
}

TEST_CASE("get_current_time throws on invalid timezone", "[time_utils]") {
    REQUIRE_THROWS_AS(get_current_time("Not/A/Timezone"), std::runtime_error);
    REQUIRE_THROWS_AS(get_current_time(""),               std::runtime_error);
    REQUIRE_THROWS_AS(get_current_time("Mars/OlympusMons"), std::runtime_error);
}

TEST_CASE("get_current_time returns different results for different timezones", "[time_utils]") {
    // Auckland and Honolulu are typically on opposite sides of the date,
    // so their formatted strings will differ at minimum in the UTC offset/abbreviation.
    const auto auckland  = get_current_time("Pacific/Auckland");
    const auto honolulu  = get_current_time("Pacific/Honolulu");
    // Both should succeed (non-empty)
    REQUIRE_FALSE(auckland.empty());
    REQUIRE_FALSE(honolulu.empty());
    // Their timezone abbreviations differ
    REQUIRE(auckland != honolulu);
}
