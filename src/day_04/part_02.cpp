#include <cassert>
#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "display/print.h"
#include "io/file_reader.h"
#include "matrix_util/matrix_util.h"

std::vector<std::vector<char>> convert_lines_into_matrix(
    const std::vector<std::string>& lines);
bool is_paper_roll_accessible(const std::vector<std::vector<char>>& matrix,
                              const Point& coordinate);
void remove_paper_roll(std::vector<std::vector<char>>& matrix,
                       const Point& coordinate);
std::vector<Point> collect_accessible_rolls(
    const std::vector<std::vector<char>>& matrix);
void remove_all_accessible_rolls(std::vector<std::vector<char>>& matrix,
                                 const std::vector<Point>& accessible_rolls);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    std::string input_file_name    = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file_name);
    std::vector<std::vector<char>> matrix = convert_lines_into_matrix(lines);

    int loop_count                        = 1;
    int removed_rolls_count               = 0;
    std::vector<Point> accessible_rolls   = collect_accessible_rolls(matrix);
    while (!accessible_rolls.empty()) {
        std::cout
            << std::format(
                   "Pass {}: Detected {} accessible rolls, removing them...",
                   loop_count, accessible_rolls.size())
            << "\n";
        remove_all_accessible_rolls(matrix, accessible_rolls);
        removed_rolls_count += static_cast<int>(accessible_rolls.size());

        accessible_rolls = collect_accessible_rolls(matrix);
        loop_count++;
    }
    std::cout << std::format(
                     "No more accessible rolls detected after {} iterations, "
                     "exiting..",
                     loop_count)
              << std::endl;
    std::cout << std::format("Total removed rolls: {}", removed_rolls_count)
              << std::endl;

    // for (const Point& roll : accessible_rolls) {
    //     std::cout << "[" << roll.row << ", " << roll.col << "]" << std::endl;
    // }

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
                              const Point& coordinate) {
    std::size_t row  = coordinate.row;
    std::size_t col  = coordinate.col;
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

void remove_paper_roll(std::vector<std::vector<char>>& matrix,
                       const Point& coordinate) {
    if (!is_valid_coordinate(matrix, coordinate)) {
        throw std::runtime_error(
            "Invalid coordinate when removing paper roll!");
    }

    std::size_t row = coordinate.row;
    std::size_t col = coordinate.col;

    char value      = matrix[row][col];

    if (value == '@') {
        matrix[row][col] = 'x';
    }
}

std::vector<Point> collect_accessible_rolls(
    const std::vector<std::vector<char>>& matrix) {
    std::vector<Point> accessible_rolls;

    if (matrix.size() == 0 || matrix[0].size() == 0) {
        throw std::runtime_error(
            "ERROR! Empty matrix when collecting accessible rolls");
    }

    for (std::size_t row = 0; row < matrix.size(); row++) {
        for (std::size_t col = 0; col < matrix[0].size(); col++) {
            Point coordinate{row, col};
            if (is_paper_roll_accessible(matrix, coordinate)) {
                accessible_rolls.push_back(coordinate);
            }
        }
    }

    return accessible_rolls;
}

void remove_all_accessible_rolls(std::vector<std::vector<char>>& matrix,
                                 const std::vector<Point>& accessible_rolls) {
    for (const Point& roll : accessible_rolls) {
        assert(is_paper_roll_accessible(matrix, roll));

        remove_paper_roll(matrix, roll);
    }
}