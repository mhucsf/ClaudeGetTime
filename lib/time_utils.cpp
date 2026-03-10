#include "time_utils.hpp"

#include <chrono>
#include <format>
#include <stdexcept>

std::string get_current_time(const std::string& iana_timezone) {
    // locate_zone throws std::runtime_error for unknown timezone names
    const auto* tz = std::chrono::locate_zone(iana_timezone);
    const auto now = std::chrono::system_clock::now();
    const std::chrono::zoned_time zoned{tz, now};
    return std::format("{:%Y-%m-%d %H:%M:%S %Z}", zoned);
}
