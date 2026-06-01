#include "day_09/compressed_grid.h"

#include <algorithm>
#include <format>
#include <iostream>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "day_09/tile.h"

std::pair<std::unordered_map<int, int>, std::unordered_map<int, int>>
CompressedGrid::compress_coordinate(
    const std::vector<int>& original_coordinates) {
    std::unordered_map<int, int> compressed_coords;
    std::unordered_map<int, int> uncompressed_coords;

    for (std::size_t i = 0; i < original_coordinates.size(); i++) {
        compressed_coords.insert(
            {original_coordinates[i], static_cast<int>(i)});
        uncompressed_coords.insert(
            {static_cast<int>(i), original_coordinates[i]});
    }

    return {compressed_coords, uncompressed_coords};
}

void CompressedGrid::print_coord_mapping(
    const std::unordered_map<int, int>& coords_map) {
    for (const auto& [key, value] : coords_map) {
        std::cout << key << " > " << value << '\n';
    }
}

void CompressedGrid::print_x_coord_mapping() {
    CompressedGrid::print_coord_mapping(m_compressed_x_coord);
}

void CompressedGrid::print_y_coord_mapping() {
    CompressedGrid::print_coord_mapping(m_compressed_y_coord);
}

CompressedGrid::CompressedGrid(const std::vector<Tile>& tiles) {
    std::cout << std::format("Constructing compressed grid with {} tiles...\n",
                             tiles.size());

    std::unordered_set<int> unique_x_coords;
    std::transform(tiles.begin(), tiles.end(),
                   std::inserter(unique_x_coords, unique_x_coords.end()),
                   [](const Tile& tile) { return tile.get_x(); });
    std::vector<int> uncompressed_x_coords(unique_x_coords.begin(),
                                           unique_x_coords.end());
    std::sort(uncompressed_x_coords.begin(), uncompressed_x_coords.end());

    std::unordered_set<int> unique_y_coords;
    std::transform(tiles.begin(), tiles.end(),
                   std::inserter(unique_y_coords, unique_y_coords.end()),
                   [](const Tile& tile) { return tile.get_y(); });
    std::vector<int> uncompressed_y_coords(unique_y_coords.begin(),
                                           unique_y_coords.end());
    std::sort(uncompressed_y_coords.begin(), uncompressed_y_coords.end());

    std::cout << std::format(
        "Collected {} unique x-coordinates and {} unique y-coordinates\n",
        uncompressed_x_coords.size(), uncompressed_y_coords.size());

    auto compressed_x_maps =
        CompressedGrid::compress_coordinate(uncompressed_x_coords);
    m_compressed_x_coord   = compressed_x_maps.first;
    m_uncompressed_x_coord = compressed_x_maps.second;
    m_compressed_grid_cols = static_cast<int>(uncompressed_x_coords.size()) - 1;

    auto compressed_y_maps =
        CompressedGrid::compress_coordinate(uncompressed_y_coords);
    m_compressed_y_coord   = compressed_y_maps.first;
    m_uncompressed_y_coord = compressed_y_maps.second;
    m_compressed_grid_rows = static_cast<int>(uncompressed_y_coords.size()) - 1;

    std::cout << std::format(
        "Compressed original grid into a grid of size {} x {}\n",
        m_compressed_grid_rows, m_compressed_grid_cols);
}
