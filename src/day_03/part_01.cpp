#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "io/file_reader.h"

std::vector<int> convert_string_to_int_battery_bank(
    const std::string& battery_bank_str);
int get_largest_joltage(const std::vector<int>& battery_bank);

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

    int total_max_joltage = 0;
    for (std::vector<int> battery_bank : battery_banks) {
        int max_joltage = get_largest_joltage(battery_bank);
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

int get_largest_joltage(const std::vector<int>& battery_bank) {
    std::size_t length = battery_bank.size();
    std::vector<int> joltage_at;
    joltage_at.resize(length);

    joltage_at[length - 1] = battery_bank[length - 1];
    int max_battery_so_far = battery_bank[length - 1];

    for (int i = static_cast<int>(length) - 2; i >= 0; i--) {
        std::size_t idx    = static_cast<std::size_t>(i);
        joltage_at[idx]    = battery_bank[idx] * 10 + max_battery_so_far;
        max_battery_so_far = std::max(max_battery_so_far, battery_bank[idx]);
    }

    std::vector<int>::iterator max_joltage_iterator =
        std::max_element(joltage_at.begin(), joltage_at.end());

    return *max_joltage_iterator;
}