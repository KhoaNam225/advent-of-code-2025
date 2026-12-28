#include <io/file_reader.h>

#include <Eigen/Core>
#include <Eigen/Dense>
#include <Eigen/LU>
#include <Eigen/QR>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <format>
#include <iostream>
#include <limits>
#include <regex>
#include <stdexcept>

const double EPSILON = 1e-5;

std::vector<std::vector<int>> get_buttons(const std::string& line) {
    std::vector<std::vector<int>> buttons;

    std::regex button_pattern(R"re(\(\d+(,\d+)*\))re");
    std::regex number_pattern(R"(\d+)");

    for (std::sregex_iterator btn_it(line.begin(), line.end(), button_pattern), end; btn_it != end; btn_it++) {
        std::string btn_str = btn_it->str();
        std::vector<int> button;

        for (std::sregex_iterator num_it(btn_str.begin(), btn_str.end(), number_pattern), end; num_it != end;
             num_it++) {
            button.push_back(std::stoi(num_it->str()));
        }
        buttons.push_back(button);
    }
    return buttons;
}

std::vector<int> get_joltage(const std::string& line) {
    std::vector<std::string> matches;

    std::regex pattern(R"re(\{\d+(,\d+)*\})re");
    for (std::sregex_iterator it(line.begin(), line.end(), pattern), end; it != end; it++) {
        matches.push_back(it->str());
    }

    if (matches.size() > 1) {
        throw std::invalid_argument(std::format("ERROR! There are more than 1 joltage matches for input {}", line));
    }

    if (matches.empty()) {
        throw std::invalid_argument(std::format("ERROR! There are no joltage matches joltage for input {}", line));
    }

    std::vector<int> joltage;
    std::string joltage_str = matches.at(0);
    std::regex number_pattern(R"(\d+)");
    for (std::sregex_iterator num_it(joltage_str.begin(), joltage_str.end(), number_pattern), end; num_it != end;
         num_it++) {
        joltage.push_back(std::stoi(num_it->str()));
    }

    return joltage;
}

Eigen::MatrixXd build_buttons_matrix(const std::vector<std::vector<int>>& buttons, const std::vector<int>& joltage) {
    const int rows = static_cast<int>(joltage.size());
    const int cols = static_cast<int>(buttons.size());

    Eigen::MatrixXd matrix(rows, cols);
    matrix.fill(0);

    for (int col = 0; col < cols; col++) {
        std::vector<int> btn = buttons.at(static_cast<std::size_t>(col));
        for (int row : btn) {
            matrix(row, col) = 1;
        }
    }

    return matrix;
}

template <typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<T>& vector) {
    int size = static_cast<int>(vector.size());
    out << "[";
    for (int i = 0; i < size; i++) {
        out << vector[static_cast<std::size_t>(i)];
        if (i < size - 1) {
            out << ",";
        }
    }
    out << "]";
    return out;
}

std::pair<std::vector<int>, Eigen::MatrixXd> do_rref(const Eigen::MatrixXd& matrix) {
    Eigen::MatrixXd rref_matrix = matrix;
    const int rows              = static_cast<int>(matrix.rows());
    const int cols              = static_cast<int>(matrix.cols());

    std::vector<int> pivot_cols;
    int row = 0;

    for (int col = 0; col < cols && row < rows; col++) {
        int candidate_pivot_row = row;

        for (int i = row + 1; i < rows; i++) {
            if (std::abs(rref_matrix(i, col)) > std::abs(rref_matrix(candidate_pivot_row, col))) {
                candidate_pivot_row = i;
            }
        }

        if (std::abs(rref_matrix(candidate_pivot_row, col)) < EPSILON) {
            continue;  // This is not a pivot col of current row
        }

        rref_matrix.row(row).swap(rref_matrix.row(candidate_pivot_row));  // Swap current row with the best candidate
        rref_matrix.row(row) /= rref_matrix(row, col);                    // Make the pivot become 1

        // Make values of the same column in every other rows become 0
        for (int i = 0; i < rows; i++) {
            if (i != row) {
                rref_matrix.row(i) -= rref_matrix(i, col) * rref_matrix.row(row);
            }
        }

        row++;
        pivot_cols.push_back(col);
    }

    return std::pair<std::vector<int>, Eigen::MatrixXd>(pivot_cols, rref_matrix);
}

std::vector<std::vector<int>> find_all_assignments_for_free_variables(int free_vars_count, int max_value) {
    std::vector<std::vector<int>> all_assignments;
    std::vector<int> current_assignment(static_cast<std::size_t>(free_vars_count));
    int current_position = free_vars_count - 1;

    while (current_position >= 0) {
        all_assignments.push_back(current_assignment);

        int i           = free_vars_count - 1;
        std::size_t idx = static_cast<std::size_t>(i);

        current_assignment[idx]++;
        while (i >= 0 && current_assignment[idx] > max_value) {
            current_assignment[idx] = 0;

            if (i > 0) {
                current_assignment[idx - 1]++;
            }

            i--;
            idx--;
        }

        current_position = std::min(current_position, i);
    }

    return all_assignments;
}

std::vector<std::vector<std::pair<int, int>>> free_variables_with_idx(
    const Eigen::MatrixXd& rref, std::vector<std::vector<int>> free_variables_assignments,
    std::vector<int> pivot_cols) {
    std::vector<int> free_cols;
    for (int i = 0; i < static_cast<int>(rref.cols()) - 1; i++) {
        bool is_pivot = std::find(pivot_cols.begin(), pivot_cols.end(), i) != pivot_cols.end();
        if (!is_pivot) {
            free_cols.push_back(i);
        }
    }

    std::vector<std::vector<std::pair<int, int>>> free_vars_with_idx;

    for (const std::vector<int>& assignment : free_variables_assignments) {
        std::vector<std::pair<int, int>> assignment_with_idx;
        for (std::size_t idx = 0; idx < assignment.size(); idx++) {
            assignment_with_idx.push_back(std::pair<int, int>(assignment[idx], free_cols[idx]));
        }
        free_vars_with_idx.push_back(assignment_with_idx);
    }

    return free_vars_with_idx;
}

int find_minimum_sum(const Eigen::MatrixXd& rref, const std::vector<int>& pivot_cols,
                     const std::vector<std::vector<std::pair<int, int>>>& free_vars_with_idx) {
    int minimum_sum = std::numeric_limits<int>::max();
    long target_col = rref.cols() - 1;

    if (free_vars_with_idx.empty()) {
        // minimum_sum = static_cast<int>(std::round(rref.col(target_col).sum()));
        // return minimum_sum;
        Eigen::ArrayXd values  = rref.col(target_col).array();
        Eigen::ArrayXd rounded = values.round();

        assert((values - rounded).abs().maxCoeff() < EPSILON && "non-integer solution");
        assert(rounded.minCoeff() >= 0 && "negative solution");

        return static_cast<int>(rounded.sum());
    }

    for (const std::vector<std::pair<int, int>>& free_vars : free_vars_with_idx) {
        bool valid      = true;
        int current_sum = 0;

        // For each row, find the assignment for the pivot value of that row
        for (int pivot_row = 0; pivot_row < static_cast<int>(pivot_cols.size()); pivot_row++) {
            double target = rref(pivot_row, target_col);

            // For each free var, we subtract them from the target
            // The remaining will be the value of the pivot variable
            for (const std::pair<int, int> free_var : free_vars) {
                auto [value, free_col] = free_var;
                target -= rref(pivot_row, free_col) * value;
            }

            // Number of button press cannot be negative
            double rounded = std::round(target);
            if (std::abs(target - rounded) > EPSILON || (target < 0 && std::abs(target) > EPSILON)) {
                valid = false;
                continue;
            }

            current_sum += static_cast<int>(std::round(target));
        }

        if (valid) {
            for (const std::pair<int, int>& free_var : free_vars) {
                current_sum += free_var.first;
            }

            minimum_sum = std::min(minimum_sum, current_sum);
        }
    }

    return minimum_sum;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0]) << std::endl;
        return 1;
    }
    int total                      = 0;
    std::string file_name          = argv[1];
    std::vector<std::string> lines = read_file_into_strings(file_name);

    for (const std::string& line : lines) {
        std::vector<std::vector<int>> buttons = get_buttons(line);
        std::vector<int> joltage              = get_joltage(line);
        int max_joltage                       = *std::max_element(joltage.begin(), joltage.end());

        Eigen::MatrixXd button_matrix         = build_buttons_matrix(buttons, joltage);
        Eigen::VectorXd target_matrix         = Eigen::Map<const Eigen::VectorXd>(
            (std::vector<double>(joltage.begin(), joltage.end())).data(), static_cast<int>(joltage.size()));

        Eigen::MatrixXd augemented_matrix(button_matrix.rows(), button_matrix.cols() + 1);
        augemented_matrix << button_matrix, target_matrix;
        auto [pivot_cols, rref_matrix] = do_rref(augemented_matrix);

        int free_variables_count       = static_cast<int>(button_matrix.cols()) - static_cast<int>(pivot_cols.size());
        std::vector<std::vector<int>> all_free_vars_assignment =
            find_all_assignments_for_free_variables(free_variables_count, max_joltage);
        std::vector<std::vector<std::pair<int, int>>> free_vars_with_idx =
            free_variables_with_idx(rref_matrix, all_free_vars_assignment, pivot_cols);

        int minimum_sum = find_minimum_sum(rref_matrix, pivot_cols, free_vars_with_idx);
        std::cout << "RESULT => " << minimum_sum << "\n";

        if (minimum_sum <= 0 || minimum_sum == std::numeric_limits<int>::max()) {
            std::cout << std::format("Line -> {}", line) << std::endl;
            for (const std::vector<int>& btn : buttons) {
                std::cout << "(";
                for (int num : btn) {
                    std::cout << num << ",";
                }
                std::cout << ") ";
            }

            std::cout << "{";
            for (double num : joltage) {
                std::cout << num << ",";
            }
            std::cout << "}\n";
            std::cout << "==== SOURCE MATRIX ====\n" << button_matrix << std::endl << std::endl;
            std::cout << "==== TARGET MATRIX ====\n" << target_matrix << std::endl << std::endl;
            std::cout << "==== AUGMENTED MATRIX ====\n" << augemented_matrix << std::endl << std::endl;
            std::cout << "==== RREF ====\n" << rref_matrix << std::endl << std::endl;
            std::cout << "==== PIVOT COLUMNS ====\n" << pivot_cols << std::endl << std::endl;
            throw std::runtime_error("INVALID RESULT! Minimum sum <= 0 or = std::numeric_limits<int>::max()!");
        }

        total += minimum_sum;
    }

    std::cout << "TOTAL => " << total << "\n";
}
