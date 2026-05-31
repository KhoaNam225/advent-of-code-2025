#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

#include "day_05/interval.h"
#include "io/file_reader.h"

std::vector<Interval> compress_intervals(
    const std::vector<Interval>& original_intervals);
int count_fresh_ingredients(const std::vector<Interval>& id_ranges,
                            const std::vector<long>& ingredients);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: " << argv[0] << " <file_input>" << std::endl;
        return 1;
    }

    std::string input_file_path    = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file_path);

    std::vector<Interval> intervals;
    std::vector<long> ingredients;
    for (const std::string& line : lines) {
        if (line.find('-') != std::string::npos) {
            std::istringstream str_stream(line);
            std::string part;

            std::getline(str_stream, part, '-');
            long start = std::stol(part);

            std::getline(str_stream, part, '-');
            long end = std::stol(part);

            Interval interval(start, end);
            intervals.push_back(interval);
        } else if (line.size() > 0) {
            long id = std::stol(line);
            ingredients.push_back(id);
        }
    }
    std::cout << std::format("Read {} ID ranges and {} ingredient IDs",
                             intervals.size(), ingredients.size())
              << std::endl;

    std::sort(intervals.begin(), intervals.end());
    std::cout << "Sorted ID ranges in ascending order" << std::endl;

    std::vector<Interval> compressed_intervals = compress_intervals(intervals);
    for (const Interval& interval : compressed_intervals) {
        std::cout << interval << "\n";
    }
    std::cout
        << std::format(
               "Compressed original ID ranges, there are now {} ID ranges",
               compressed_intervals.size())
        << std::endl;

    long fresh_ingredients_count =
        count_fresh_ingredients(compressed_intervals, ingredients);
    std::cout << std::format("Fresh ingredients count: {}",
                             fresh_ingredients_count)
              << std::endl;
    return 0;
}

std::vector<Interval> compress_intervals(
    const std::vector<Interval>& original_intervals) {
    std::vector<Interval> compressed_intervals;
    compressed_intervals.reserve(original_intervals.size());

    Interval current_interval = original_intervals[0];
    for (const Interval& interval : original_intervals) {
        if (current_interval.overlaps(interval)) {
            current_interval = current_interval.merge_with(interval);
        } else {
            compressed_intervals.push_back(current_interval);
            current_interval = interval;
        }
    }
    compressed_intervals.push_back(current_interval);

    return compressed_intervals;
}

int count_fresh_ingredients(const std::vector<Interval>& id_ranges,
                            const std::vector<long>& ingredients) {
    std::unordered_set<long> fresh_ingredients;
    for (long ingredient : ingredients) {
        for (const Interval& id_range : id_ranges) {
            if (id_range.contains(ingredient)) {
                fresh_ingredients.insert(ingredient);
                continue;
            }
        }
    }

    return static_cast<int>(fresh_ingredients.size());
}
