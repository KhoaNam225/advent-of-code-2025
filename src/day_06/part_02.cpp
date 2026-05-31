#include <format>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

#include "io/file_reader.h"

std::vector<std::vector<char>> convert_str_vector_to_chars_matrix(
    const std::vector<std::string>& str_vectors);
std::vector<int> get_delimiting_column_indices(
    const std::vector<std::vector<char>>& expressions_matrix);
long long collect_operand_at_column(
    const std::vector<std::vector<char>>& expressions_matrix, int col);
char collect_operator_at_column(
    const std::vector<std::vector<char>>& expressions_matrix, int start_col,
    int end_col);
long long evaluate_single_math_problem(
    const std::vector<std::vector<char>>& expressions_matrix, int start_col,
    int end_col);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0])
                  << std::endl;
        return 1;
    }

    std::string input_file         = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file);

    std::vector<std::vector<char>> char_matrix =
        convert_str_vector_to_chars_matrix(lines);

    for (const std::vector<char>& row : char_matrix) {
        for (const char c : row) {
            std::cout << c;
        }
        std::cout << std::endl;
    }

    std::vector<int> delimiter_columns =
        get_delimiting_column_indices(char_matrix);
    long long total = 0;
    for (std::size_t end_col_idx = 0; end_col_idx < delimiter_columns.size();
         end_col_idx++) {
        int end_col   = delimiter_columns[end_col_idx];
        int start_col = 0;
        if (end_col_idx > 0) {
            start_col = delimiter_columns[end_col_idx - 1] + 1;
        }

        long long single_result =
            evaluate_single_math_problem(char_matrix, start_col, end_col);
        total += single_result;

        std::cout << " = " << single_result << std::endl;
    }

    std::cout << "Evaluated " << delimiter_columns.size() << " problems"
              << std::endl;
    std::cout << "TOTAL = " << total << std::endl;
    return 0;
}

std::vector<std::vector<char>> convert_str_vector_to_chars_matrix(
    const std::vector<std::string>& str_vectors) {
    std::vector<std::vector<char>> matrix;
    matrix.reserve(str_vectors.size());

    for (const std::string& str : str_vectors) {
        std::vector<char> char_vector(str.begin(), str.end());
        matrix.push_back(char_vector);
    }

    return matrix;
}

std::vector<int> get_delimiting_column_indices(
    const std::vector<std::vector<char>>& expressions_matrix) {
    const std::size_t rows = expressions_matrix.size();

    if (rows == 0) {
        throw std::runtime_error(
            "Get delimiting column indices with matrix with 0 rows");
    }

    const std::size_t cols = expressions_matrix[0].size();

    if (cols == 0) {
        throw std::runtime_error(
            "Get delimiting column indices with matrix with 0 cols");
    }

    std::vector<int> delimiter_cols_indices;
    for (std::size_t col = 0; col < cols; col++) {
        bool is_delimiter_col = true;
        for (std::size_t row = 0; row < rows; row++) {
            if (expressions_matrix[row][col] != ' ') {
                is_delimiter_col = false;
                break;
            }
        }

        if (is_delimiter_col) {
            delimiter_cols_indices.push_back(static_cast<int>(col));
        }
    }

    delimiter_cols_indices.push_back(static_cast<int>(cols));
    return delimiter_cols_indices;
}

long long collect_operand_at_column(
    const std::vector<std::vector<char>>& expressions_matrix, int col) {
    std::size_t col_idx = static_cast<std::size_t>(col);
    std::string operand;
    operand.reserve(expressions_matrix.size() - 1);

    for (std::size_t row = 0; row < expressions_matrix.size() - 1; row++) {
        operand += expressions_matrix[row][col_idx];
    }

    long long result = 0;
    if (operand.size() > 0) {
        result = std::stoll(operand);
    }

    return result;
}

char collect_operator_at_column(
    const std::vector<std::vector<char>>& expressions_matrix, int col) {
    std::size_t rows    = expressions_matrix.size();
    std::size_t col_idx = static_cast<std::size_t>(col);

    return expressions_matrix[rows - 1][col_idx];
}

long long evaluate_single_math_problem(
    const std::vector<std::vector<char>>& expressions_matrix, int start_col,
    int end_col) {
    std::cout << std::format("[{}, {}] ", start_col, end_col);
    std::vector<long long> operands;
    operands.reserve(expressions_matrix.size() - 1);

    for (int col = end_col - 1; col >= start_col; col--) {
        long long operand = collect_operand_at_column(expressions_matrix, col);
        operands.push_back(operand);
    }

    char op = collect_operator_at_column(expressions_matrix, start_col);

    long long accumulated_result = 0;
    long long initial_value      = op == '*' ? 1 : 0;
    accumulated_result =
        std::accumulate(operands.begin(), operands.end(), initial_value,
                        [op](long long acc, long long curr) {
                            if (op == '*') {
                                return acc * curr;
                            }

                            if (op == '+') {
                                return acc + curr;
                            }

                            throw std::runtime_error(std::format(
                                "Unrecognised operator of type {}", op));
                        });

    for (long long operand : operands) {
        std::cout << operand << " ";
    }
    std::cout << op;

    return accumulated_result;
}