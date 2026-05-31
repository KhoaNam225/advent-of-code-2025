#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "display/print.h"
#include "io/file_reader.h"

std::vector<int> convert_string_to_int_battery_bank(
    const std::string& battery_bank_str);
long get_largest_joltage(const std::vector<int>& battery_bank,
                         std::size_t turn_on_count);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Missing required arguments!" << std::endl;
        std::cout << "How to use: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    std::string input_file         = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file);
    std::vector<std::vector<int>> battery_banks;

    for (std::string line : lines) {
        std::vector<int> battery_bank =
            convert_string_to_int_battery_bank(line);
        battery_banks.push_back(battery_bank);
    }

    long total_max_joltage                     = 0;
    std::size_t number_of_batteries_to_turn_on = 12;
    for (std::vector<int> battery_bank : battery_banks) {
        long max_joltage =
            get_largest_joltage(battery_bank, number_of_batteries_to_turn_on);
        for (int battery : battery_bank) {
            std::cout << battery;
        }
        std::cout << " --> " << max_joltage << std::endl;
        total_max_joltage += max_joltage;
    }
    std::cout << "Max joltage: " << total_max_joltage << std::endl;

    return 0;
}

std::vector<int> convert_string_to_int_battery_bank(
    const std::string& battery_bank_str) {
    std::vector<int> battery_bank;

    for (char c : battery_bank_str) {
        battery_bank.push_back(c - 48);
    }

    return battery_bank;
}

long get_largest_joltage(const std::vector<int>& battery_bank,
                         std::size_t turn_on_count) {
    std::size_t batteries_count = battery_bank.size();
    std::vector<std::vector<long>> max_joltage_dp(
        turn_on_count, std::vector<long>(batteries_count, 0));

    for (std::size_t i = 0; i < turn_on_count; i++) {
        long prev_joltage = 0;
        for (int j = static_cast<int>(batteries_count - 1 - i); j >= 0; j--) {
            std::size_t j_idx    = static_cast<std::size_t>(j);
            long current_joltage = (long)std::pow(10, i) * battery_bank[j_idx];
            long prev_max_joltage =
                i == 0 ? 0 : max_joltage_dp[i - 1][j_idx + 1];
            current_joltage += prev_max_joltage;

            long max_joltage         = std::max(current_joltage, prev_joltage);
            prev_joltage             = max_joltage;
            max_joltage_dp[i][j_idx] = max_joltage;
        }
    }

    return max_joltage_dp[turn_on_count - 1][0];
}