#include "time_utils.hpp"

#include <array>
#include <iostream>
#include <ranges>
#include <string_view>

struct city_info {
    std::string_view name;
    std::string_view timezone;
};

constexpr std::array<city_info, 25> cities{{
    {"Tokyo",        "Asia/Tokyo"},
    {"Delhi",        "Asia/Kolkata"},
    {"Shanghai",     "Asia/Shanghai"},
    {"Dhaka",        "Asia/Dhaka"},
    {"São Paulo",    "America/Sao_Paulo"},
    {"Cairo",        "Africa/Cairo"},
    {"Mexico City",  "America/Mexico_City"},
    {"Beijing",      "Asia/Shanghai"},
    {"Mumbai",       "Asia/Kolkata"},
    {"Osaka",        "Asia/Tokyo"},
    {"Chongqing",    "Asia/Shanghai"},
    {"Karachi",      "Asia/Karachi"},
    {"Istanbul",     "Europe/Istanbul"},
    {"Kinshasa",     "Africa/Kinshasa"},
    {"Lagos",        "Africa/Lagos"},
    {"Buenos Aires", "America/Argentina/Buenos_Aires"},
    {"Kolkata",      "Asia/Kolkata"},
    {"Manila",       "Asia/Manila"},
    {"Tianjin",      "Asia/Shanghai"},
    {"Guangzhou",    "Asia/Shanghai"},
    {"Rio de Janeiro","America/Sao_Paulo"},
    {"Lahore",       "Asia/Karachi"},
    {"Bangalore",    "Asia/Kolkata"},
    {"Moscow",       "Europe/Moscow"},
    {"Shenzhen",     "Asia/Shanghai"},
}};

int main() {
    std::cout << "Select a city to display the current time:\n\n";
    for (auto [i, city] : cities | std::views::enumerate) {
        std::cout << "  " << (i + 1) << ". " << city.name << "\n";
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
