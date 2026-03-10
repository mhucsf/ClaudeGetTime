#pragma once

#include <string>

// Returns the current local time in the given IANA timezone as a formatted string.
// Format: "YYYY-MM-DD HH:MM:SS TZ_ABBREV"
// Throws std::runtime_error if the timezone name is not recognized.
std::string get_current_time(const std::string& iana_timezone);
