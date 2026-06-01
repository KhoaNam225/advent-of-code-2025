#include "day_09/compressed_grid.h"

#include <algorithm>
#include <format>
#include <iostream>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "day_09/tile.h"

bool is_inside_polygon(const std::vector<Vector>& polygon, const double x, const double y) {
    int intersect_line = 0;
    for (const Vector& poly_vector : polygon) {
        if (poly_vector.contains(x, y)) return true;

        if (poly_vector.is_intersected_with(x, y)) intersect_line++;
    }

    return intersect_line % 2 == 1;
}

std::pair<std::unordered_map<int, int>, std::unordered_map<int, int>> CompressedGrid::compress_coordinate(
    const std::vector<int>& original_coordinates) {
    std::unordered_map<int, int> compressed_coords;
    std::unordered_map<int, int> uncompressed_coords;

    for (std::size_t i = 0; i < original_coordinates.size(); i++) {
        compressed_coords.insert({original_coordinates[i], static_cast<int>(i)});
        uncompressed_coords.insert({static_cast<int>(i), original_coordinates[i]});
    }

    return {compressed_coords, uncompressed_coords};
}

void CompressedGrid::print_coord_mapping(const std::unordered_map<int, int>& coords_map) {
    for (const auto& [key, value] : coords_map) {
        std::cout << key << " > " << value << '\n';
    }
}

void CompressedGrid::print_x_coord_mapping() { CompressedGrid::print_coord_mapping(m_compressed_x_coord); }

void CompressedGrid::print_y_coord_mapping() { CompressedGrid::print_coord_mapping(m_compressed_y_coord); }

CompressedGrid::CompressedGrid(const std::vector<Tile>& tiles) {
    std::cout << std::format("Constructing compressed grid with {} tiles...\n", tiles.size());

    std::unordered_set<int> unique_x_coords;
    std::transform(tiles.begin(), tiles.end(), std::inserter(unique_x_coords, unique_x_coords.end()),
                   [](const Tile& tile) { return tile.get_x(); });
    std::vector<int> uncompressed_x_coords(unique_x_coords.begin(), unique_x_coords.end());
    std::sort(uncompressed_x_coords.begin(), uncompressed_x_coords.end());

    std::unordered_set<int> unique_y_coords;
    std::transform(tiles.begin(), tiles.end(), std::inserter(unique_y_coords, unique_y_coords.end()),
                   [](const Tile& tile) { return tile.get_y(); });
    std::vector<int> uncompressed_y_coords(unique_y_coords.begin(), unique_y_coords.end());
    std::sort(uncompressed_y_coords.begin(), uncompressed_y_coords.end());

    std::cout << std::format("Collected {} unique x-coordinates and {} unique y-coordinates\n",
                             uncompressed_x_coords.size(), uncompressed_y_coords.size());

    auto compressed_x_maps = CompressedGrid::compress_coordinate(uncompressed_x_coords);
    m_compressed_x_coord   = compressed_x_maps.first;
    m_uncompressed_x_coord = compressed_x_maps.second;
    m_compressed_grid_cols = static_cast<int>(uncompressed_x_coords.size());

    auto compressed_y_maps = CompressedGrid::compress_coordinate(uncompressed_y_coords);
    m_compressed_y_coord   = compressed_y_maps.first;
    m_uncompressed_y_coord = compressed_y_maps.second;
    m_compressed_grid_rows = static_cast<int>(uncompressed_y_coords.size());

    std::cout << std::format("Compressed original grid into a grid of size {} x {}\n", m_compressed_grid_rows,
                             m_compressed_grid_cols);
}

std::vector<std::vector<int>> CompressedGrid::build_cell_position_grid(const std::vector<Vector>& polygon) {
    std::cout << std::format("Building cell position grid for polygon with {} vectors\n", polygon.size());
    std::vector<std::vector<int>> cell_position_grid;
    cell_position_grid.reserve(static_cast<std::size_t>(m_compressed_grid_rows) - 1);

    for (int row = 0; row < m_compressed_grid_rows - 1; row++) {
        std::vector<int> cols;
        cols.reserve(static_cast<std::size_t>(m_compressed_grid_cols) - 1);

        for (int col = 0; col < m_compressed_grid_cols - 1; col++) {
            double mid_point_x = static_cast<double>(m_uncompressed_x_coord[col] + m_uncompressed_x_coord[col + 1]) / 2;
            double mid_point_y = static_cast<double>(m_uncompressed_y_coord[row] + m_uncompressed_y_coord[row + 1]) / 2;

            bool inside_polygon = is_inside_polygon(polygon, mid_point_x, mid_point_y);
            std::cout << std::format("Mid point [{}, {}] is {}\n", mid_point_x, mid_point_y,
                                     inside_polygon ? "inside" : "outside");
            cols.push_back(inside_polygon);
        }

        cell_position_grid.push_back(cols);
    }

    return cell_position_grid;
}

int CompressedGrid::get_prefix_sum_at(const std::vector<std::vector<int>>& prefix_sum_grid, const int row,
                                      const int col) const {
    if (row < 0 || col < 0) return 0;

    return prefix_sum_grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
}

std::vector<std::vector<int>> CompressedGrid::build_prefix_sum_grid(
    const std::vector<std::vector<int>>& cells_position_grid) const {
    std::cout << std::format("Building prefix sum grid for cell position grid of dimension {}x{}\n",
                             m_compressed_grid_rows - 1, m_compressed_grid_cols - 1);
    std::vector<std::vector<int>> prefix_sum_grid(
        static_cast<std::size_t>(m_compressed_grid_rows - 1),
        std::vector<int>(static_cast<std::size_t>(m_compressed_grid_cols - 1), 0));

    for (int row = 0; row < m_compressed_grid_rows - 1; row++) {
        for (int col = 0; col < m_compressed_grid_cols - 1; col++) {
            if (row == 0 && col == 0) {
                prefix_sum_grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] =
                    cells_position_grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
                continue;
            }

            int left_sum    = CompressedGrid::get_prefix_sum_at(prefix_sum_grid, row, col - 1);
            int up_sum      = CompressedGrid::get_prefix_sum_at(prefix_sum_grid, row - 1, col);
            int up_left_sum = CompressedGrid::get_prefix_sum_at(prefix_sum_grid, row - 1, col - 1);
            int sum         = left_sum + up_sum - up_left_sum +
                      cells_position_grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];

            prefix_sum_grid[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] = sum;
        }
    }

    return prefix_sum_grid;
}
