#include <iostream>
#include <string>
#include <vector>

#include "display/print.h"
#include "io/file_reader.h"
#include "matrix_util/matrix_util.h"

std::vector<std::vector<char>> convert_lines_into_matrix(
    const std::vector<std::string>& lines);
bool is_paper_roll_accessible(const std::vector<std::vector<char>>& matrix,
                              std::size_t row, std::size_t col);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    std::string input_file_path    = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file_path);
    std::vector<std::vector<char>> matrix = convert_lines_into_matrix(lines);

    std::size_t rows                      = matrix.size();
    std::size_t cols                      = matrix[0].size();

    int total_accessible_rolls_count      = 0;
    for (std::size_t row = 0; row < rows; row++) {
        for (std::size_t col = 0; col < cols; col++) {
            if (is_paper_roll_accessible(matrix, row, col)) {
                total_accessible_rolls_count++;
            }
        }
    }

    std::cout << "Total accessible rolls: " << total_accessible_rolls_count
              << std::endl;

    return 0;
}

std::vector<std::vector<char>> convert_lines_into_matrix(
    const std::vector<std::string>& lines) {
    if (lines.size() == 0 || lines[0].size() == 0) {
        throw std::runtime_error("There are no lines to parse into matrix");
    }

    std::size_t rows = lines.size();
    std::vector<std::vector<char>> matrix;
    matrix.reserve(rows);

    for (const std::string& line : lines) {
        std::vector<char> chars(line.begin(), line.end());
        matrix.push_back(chars);
    }

    return matrix;
}

bool is_paper_roll_accessible(const std::vector<std::vector<char>>& matrix,
                              std::size_t row, std::size_t col) {
    std::size_t rows = matrix.size();
    std::size_t cols = matrix[0].size();

    if (row < 0 || row >= rows) {
        throw std::runtime_error(
            "Row index out of bound when checking paper roll accessibility");
    }

    if (col < 0 || col >= cols) {
        throw std::runtime_error(
            "Column index out of bound when checking paper roll accessibility");
    }

    if (matrix[row][col] != '@') return false;

    int surrounding_rolls_count = 0;
    if (is_valid_coordinate(matrix, row - 1, col - 1) &&
        matrix[row - 1][col - 1] == '@') {
        surrounding_rolls_count++;
    }

    if (is_valid_coordinate(matrix, row - 1, col) &&
        matrix[row - 1][col] == '@') {
        surrounding_rolls_count++;
    }

    if (is_valid_coordinate(matrix, row - 1, col + 1) &&
        matrix[row - 1][col + 1] == '@') {
        surrounding_rolls_count++;
    }

    if (is_valid_coordinate(matrix, row, col - 1) &&
        matrix[row][col - 1] == '@') {
        surrounding_rolls_count++;
    }

    if (is_valid_coordinate(matrix, row, col + 1) &&
        matrix[row][col + 1] == '@') {
        surrounding_rolls_count++;
    }

    if (is_valid_coordinate(matrix, row + 1, col - 1) &&
        matrix[row + 1][col - 1] == '@') {
        surrounding_rolls_count++;
    }

    if (is_valid_coordinate(matrix, row + 1, col) &&
        matrix[row + 1][col] == '@') {
        surrounding_rolls_count++;
    }

    if (is_valid_coordinate(matrix, row + 1, col + 1) &&
        matrix[row + 1][col + 1] == '@') {
        surrounding_rolls_count++;
    }

    return surrounding_rolls_count < 4;
}