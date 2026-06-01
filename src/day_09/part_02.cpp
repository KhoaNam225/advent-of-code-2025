#include <iostream>
#include <vector>

#include "day_09/compressed_grid.h"
#include "day_09/tile.h"
#include "day_09/vector.h"
#include "io/file_reader.h"
#include "string_util/string_util.h"

Tile parse_line_into_tile(const std::string& line);
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0]) << std::endl;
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

    std::vector<Vector> main_vectors;
    main_vectors.reserve(tiles.size());
    for (std::size_t i = 0; i < tiles.size(); i++) {
        const Tile& vertex_a = tiles[i];
        const Tile& vertex_b = tiles[(i + 1) % tiles.size()];
        Vector new_vector(vertex_a, vertex_b);
        main_vectors.push_back(new_vector);
    }

    std::cout << "MAIN VECTORS" << std::endl;
    for (const Vector& vector : main_vectors) {
        std::cout << vector << "\n";
    }
    std::cout << std::endl;

    CompressedGrid compressed_grid(tiles);

    std::cout << "\nCELLS POSITION GRID\n";
    std::vector<std::vector<int>> cell_position_grid = compressed_grid.build_cell_position_grid(main_vectors);

    std::cout << "\nPREFIX SUM GRID\n";
    std::vector<std::vector<int>> prefix_sum_grid = compressed_grid.build_prefix_sum_grid(cell_position_grid);

    std::cout << "\nLARGEST RECT SUM\n";
    long long largest_rect = compressed_grid.get_largest_sub_rectangle(prefix_sum_grid);
    std::cout << std::format("RESULT:{}\n", largest_rect);
    return 0;
}

Tile parse_line_into_tile(const std::string& line) {
    std::vector<std::string> parts = split_string_by_delimiter(line, ',');
    int x                          = std::stoi(parts[0]);
    int y                          = std::stoi(parts[1]);
    Tile tile                      = Tile(x, y);

    return tile;
}
