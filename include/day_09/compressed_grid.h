#ifndef COMPRESSED_GRID_H
#define COMPRESSED_GRID_H

#include <unordered_map>
#include <utility>
#include <vector>

#include "day_09/tile.h"
#include "day_09/vector.h"

class CompressedGrid {
   private:
    int m_compressed_grid_rows;
    int m_compressed_grid_cols;

    std::unordered_map<int, int> m_compressed_x_coord;
    std::unordered_map<int, int> m_compressed_y_coord;

    std::unordered_map<int, int> m_uncompressed_x_coord;
    std::unordered_map<int, int> m_uncompressed_y_coord;

    std::pair<std::unordered_map<int, int>, std::unordered_map<int, int>> compress_coordinate(
        const std::vector<int>& original_coordinates);

    int get_prefix_sum_at(const std::vector<std::vector<int>>& prefix_sum_grid, const int row, const int col) const;

    void print_coord_mapping(const std::unordered_map<int, int>& coords_map);

   public:
    CompressedGrid(const std::vector<Tile>& tiles);

    void print_x_coord_mapping();
    void print_y_coord_mapping();

    std::vector<std::vector<int>> build_cell_position_grid(const std::vector<Vector>& polygon);

    std::vector<std::vector<int>> build_prefix_sum_grid(const std::vector<std::vector<int>>& cells_position_grid) const;
};
#endif
