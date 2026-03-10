#include "time_utils.hpp"

#include <array>
#include <iostream>
#include <string_view>

struct city_info {
    std::string_view name;
    std::string_view timezone;
};

constexpr std::array<city_info, 10> cities{{
    {"San Francisco",        "America/Los_Angeles"},
    {"Vancouver",            "America/Vancouver"},
    {"Chicago",              "America/Chicago"},
    {"New York",             "America/New_York"},
    {"London",               "Europe/London"},
    {"Milan",                "Europe/Rome"},
    {"Wayne, Pennsylvania",  "America/New_York"},
    {"High Springs, Florida","America/New_York"},
    {"Shenzhen, China",      "Asia/Shanghai"},
    {"Melbourne, Australia", "Australia/Melbourne"},
}};

int main() {
    std::cout << "Select a city to display the current time:\n\n";
    for (std::size_t i = 0; i < cities.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << cities[i].name << "\n";
    }

    std::cout << "\nEnter choice (1-" << cities.size() << "): ";

    int choice{};
    if (!(std::cin >> choice)) {
        std::cerr << "Error: invalid input.\n";
        return 1;
    }

    if (choice < 1 || static_cast<std::size_t>(choice) > cities.size()) {
        std::cerr << "Error: choice must be between 1 and " << cities.size() << ".\n";
        return 1;
    }

    const auto& city = cities[static_cast<std::size_t>(choice - 1)];

    try {
        const auto time_str = get_current_time(std::string{city.timezone});
        std::cout << "\nCurrent time in " << city.name << ": " << time_str << "\n";
    } catch (const std::exception& ex) {
        std::cerr << "Error retrieving time: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
