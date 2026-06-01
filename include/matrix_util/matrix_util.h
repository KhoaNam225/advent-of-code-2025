#ifndef MATRIX_UTIL_H
#define MATRIX_UTIL_H

#include <cstddef>
#include <iostream>
#include <vector>

struct Point {
    std::size_t row;
    std::size_t col;
};

template <typename T>
void print_matrix(const std::vector<std::vector<T>>& matrix) {
    std::cout << "\n";

    for (std::size_t row = 0; row < matrix.size(); row++) {
        for (std::size_t col = 0; col < matrix[0].size(); col++) {
            std::cout << matrix[row][col] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

template <typename T>
bool is_valid_coordinate(const std::vector<std::vector<T>>& matrix, std::size_t row, std::size_t col) {
    std::size_t rows = matrix.size();

    if (rows == 0) return false;

    std::size_t cols = matrix[0].size();

    if (cols == 0) return false;

    if (row < 0 || row >= rows) return false;
    if (col < 0 || col >= cols) return false;

    return true;
}

template <typename T>
bool is_valid_coordinate(const std::vector<std::vector<T>>& matrix, const Point& coordinate) {
    std::size_t row  = coordinate.row;
    std::size_t col  = coordinate.col;
    std::size_t rows = matrix.size();

    if (rows == 0) return false;

    std::size_t cols = matrix[0].size();

    if (cols == 0) return false;

    if (row < 0 || row >= rows) return false;
    if (col < 0 || col >= cols) return false;

    return true;
}

template <typename T>
std::vector<std::vector<T>> transpose_matrix(const std::vector<std::vector<T>>& matrix) {
    std::size_t rows = matrix.size();

    if (rows == 0) {
        throw std::runtime_error("Transposing matrix with no rows");
    }

    std::size_t cols = matrix[0].size();

    if (cols == 0) {
        throw std::runtime_error("Transposing matrix with no columns");
    }

    std::vector<std::vector<T>> transposed(cols, std::vector<T>(rows));

    for (std::size_t row = 0; row < rows; row++) {
        for (std::size_t col = 0; col < cols; col++) {
            transposed[col][row] = matrix[row][col];
        }
    }

    return transposed;
}
#endif
