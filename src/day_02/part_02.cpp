#include <cassert>
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "io/file_reader.h"

std::vector<long> parse_id_range(const std::string& id_range_str);
bool is_invalid_id(long id);
std::vector<long> get_invalid_ids_within_range(
    const std::vector<long>& id_range);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file_name>\n";

        return 1;
    }

    std::string input_file         = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file);
    std::string input              = lines[0];
    std::stringstream input_sstream(input);

    std::string id_range;
    std::vector<long> all_invalid_ids;
    while (std::getline(input_sstream, id_range, ',')) {
        std::vector<long> parsed_id_range = parse_id_range(id_range);

        assert(parsed_id_range.size() == 2);

        std::vector<long> invalid_ids =
            get_invalid_ids_within_range(parsed_id_range);

        all_invalid_ids.insert(all_invalid_ids.end(), invalid_ids.begin(),
                               invalid_ids.end());
    }

    long long result = 0;
    for (long id : all_invalid_ids) {
        result += static_cast<long long>(id);
    }
    std::cout << "Result: " << result << std::endl;
    return 0;
}

std::vector<long> parse_id_range(const std::string& id_range_str) {
    std::vector<long> parsed_range;
    parsed_range.reserve(2);  // A range always has 2 items
    std::stringstream id_range_sstream(id_range_str);
    std::string token;
    try {
        while (std::getline(id_range_sstream, token, '-')) {
            parsed_range.push_back(std::stol(token));
        }
    } catch (const std::invalid_argument& e) {
        std::cerr << "ERROR when parsing id range: Invalid argument when "
                     "converting from string to long"
                  << std::endl;
    } catch (const std::out_of_range& e) {
        std::cerr << "ERROR when parsing id range: Number too large"
                  << std::endl;
    }

    return parsed_range;
}

std::vector<long> get_invalid_ids_within_range(
    const std::vector<long>& id_range) {
    std::vector<long> invalid_ids;
    long start = id_range[0];
    long end   = id_range[1];

    for (long id = start; id <= end; id++) {
        if (is_invalid_id(id)) {
            invalid_ids.push_back(id);
        }
    }

    return invalid_ids;
}

bool is_invalid_id(long id) {
    std::string id_str = std::to_string(id);
    size_t max_length  = id_str.length() / 2;

    for (size_t sub_str_size = 1; sub_str_size <= max_length; sub_str_size++) {
        if (id_str.length() % sub_str_size != 0) continue;

        bool is_invalid = true;
        for (size_t char_idx = sub_str_size; char_idx < id_str.length();
             char_idx++) {
            if (id_str[char_idx] != id_str[char_idx % sub_str_size]) {
                is_invalid = false;
                break;
            }
        }

        if (is_invalid) {
            return true;
        }
    }

    return false;
}