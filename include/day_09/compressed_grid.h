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

    std::pair<std::unordered_map<int, int>, std::unordered_map<int, int>>
    compress_coordinate(const std::vector<int>& original_coordinates);

    void print_coord_mapping(const std::unordered_map<int, int>& coords_map);

   public:
    CompressedGrid(const std::vector<Tile>& tiles);

    void print_x_coord_mapping();
    void print_y_coord_mapping();

    std::vector<std::vector<int>> build_cell_position_grid(
        const std::vector<Vector>& polygon);
};
#endif
