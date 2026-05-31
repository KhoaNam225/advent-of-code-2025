#include <cmath>
#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "day_09/tile.h"
#include "io/file_reader.h"
#include "string_util/string_util.h"

Tile parse_line_into_tile(const std::string& line);
long long find_largest_rectangle_area(const std::vector<Tile>& tiles);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0])
                  << std::endl;
        return 1;
    }

    std::string file_name          = argv[1];
    std::vector<std::string> lines = read_file_into_strings(file_name);

    std::vector<Tile> tiles;
    tiles.reserve(lines.size());
    for (const std::string& line : lines) {
        Tile tile = parse_line_into_tile(line);
        tiles.push_back(tile);
    }

    std::cout << std::format("Checking {} tiles to find largest rectangle\n",
                             tiles.size());
    long long largest_rect = find_largest_rectangle_area(tiles);
    std::cout << std::format("LARGEST RECTANGLE AREA: {}\n", largest_rect);

    return 0;
}

Tile parse_line_into_tile(const std::string& line) {
    std::vector<std::string> parts = split_string_by_delimiter(line, ',');
    int x                          = std::stoi(parts[0]);
    int y                          = std::stoi(parts[1]);
    Tile tile                      = Tile(x, y);

    return tile;
}

long long find_largest_rectangle_area(const std::vector<Tile>& tiles) {
    long long largest_area = 0;

    for (std::size_t i = 0; i < tiles.size(); i++) {
        for (std::size_t j = i + 1; j < tiles.size(); j++) {
            long long current_area = tiles[i].rectangle_area_with(tiles[j]);
            largest_area =
                current_area > largest_area ? current_area : largest_area;
        }
    }

    return largest_area;
}