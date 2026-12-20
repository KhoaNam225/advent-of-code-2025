#include <io/file_reader.h>

#include <Eigen/Core>
#include <Eigen/Dense>
#include <Eigen/LU>
#include <Eigen/QR>
#include <cmath>
#include <format>
#include <iostream>
#include <limits>
#include <regex>
#include <stdexcept>

template <typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<T>& vector) {
    out << "[";
    for (int i = 0; i < vector.size(); i++) {
        out << vector[i];
        if (i < vector.size() - 1) {
            out << ",";
        }
    }
    out << "]";
    return out;
}

void print_odormeter_sequence(std::vector<int>& values, int max_value) {
    int size          = values.size();
    int current_digit = size - 1;

    while (current_digit >= 0) {
        std::cout << values << std::endl;

        int i = size - 1;
        values[i]++;
        while (values[i] > max_value && i >= 0) {
            values[i] = 0;
            if (i > 0) values[i - 1]++;
            i--;
        }
        current_digit = std::min(current_digit, i);
    }
}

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

std::vector<double> get_joltage(const std::string& line) {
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

    std::vector<double> joltage;
    std::string joltage_str = matches.at(0);
    std::regex number_pattern(R"(\d+)");
    for (std::sregex_iterator num_it(joltage_str.begin(), joltage_str.end(), number_pattern), end; num_it != end;
         num_it++) {
        joltage.push_back(std::stod(num_it->str()));
    }

    return joltage;
}

Eigen::MatrixXd build_buttons_matrix(const std::vector<std::vector<int>>& buttons, const std::vector<double>& joltage) {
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

std::pair<Eigen::MatrixXd, Eigen::MatrixXd> solve_matrix(const Eigen::MatrixXd& src_matrix,
                                                         const Eigen::MatrixXd& target_matrix) {
    Eigen::ColPivHouseholderQR<Eigen::MatrixXd> qr = src_matrix.colPivHouseholderQr();
    Eigen::FullPivLU full_pivot                    = src_matrix.fullPivLu();
    Eigen::MatrixXd kernel                         = full_pivot.kernel();
    Eigen::MatrixXd simple_solution                = qr.solve(target_matrix);

    std::pair<Eigen::MatrixXd, Eigen::MatrixXd> pair(kernel, simple_solution);
    return pair;
}

bool contains_no_negatives_values(const Eigen::MatrixXd& matrix) {
    int cols = static_cast<int>(matrix.cols());
    int rows = static_cast<int>(matrix.rows());

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (matrix(row, col) < 0) {
                return false;
            }
        }
    }

    return true;
}

double sum_matrix(const Eigen::MatrixXd& matrix) {
    double sum = 0;
    int cols   = static_cast<int>(matrix.cols());
    int rows   = static_cast<int>(matrix.rows());

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            sum += matrix(row, col);
        }
    }

    return sum;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0]) << std::endl;
        return 1;
    }

    std::string file_name          = argv[1];
    std::vector<std::string> lines = read_file_into_strings(file_name);

    // for (const std::string& line : lines) {
    //     std::vector<std::vector<int>> buttons = get_buttons(line);
    //     std::vector<double> joltage           = get_joltage(line);

    //     std::cout << std::format("Line -> {}", line) << std::endl;
    //     for (const std::vector<int>& btn : buttons) {
    //         std::cout << "(";
    //         for (int num : btn) {
    //             std::cout << num << ",";
    //         }
    //         std::cout << ") ";
    //     }

    //     std::cout << "{";
    //     for (double num : joltage) {
    //         std::cout << num << ",";
    //     }
    //     std::cout << "}\n";

    //     Eigen::MatrixXd button_matrix = build_buttons_matrix(buttons, joltage);
    //     Eigen::VectorXd target_matrix =
    //         Eigen::Map<const Eigen::VectorXd>(joltage.data(), static_cast<int>(joltage.size()));
    //     std::cout << "SOURCE MATRIX >>> \n" << button_matrix << std::endl << std::endl;
    //     std::cout << "TARGET MATRIX >>> \n" << target_matrix << std::endl << std::endl;

    //     auto [kernel, simple_solution] = solve_matrix(button_matrix, target_matrix);
    //     std::cout << "Kernel >>> \n" << kernel << std::endl << std::endl;
    //     std::cout << "Simple solution >>> \n" << simple_solution << std::endl << std::endl;
    // }
    Eigen::MatrixXd A(4, 6);
    Eigen::MatrixXd b(4, 1);

    A << 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 0;
    b << 3, 5, 4, 7;

    Eigen::ColPivHouseholderQR<Eigen::MatrixXd> qr = A.colPivHouseholderQr();
    Eigen::FullPivLU full_pivot                    = A.fullPivLu();
    Eigen::MatrixXd kernel                         = full_pivot.kernel();
    Eigen::MatrixXd simple_solution                = qr.solve(b);

    std::cout << A << std::endl;
    std::cout << "KERNEL >>> " << std::endl;
    std::cout << kernel << std::endl;
    std::cout << "RANK: " << kernel.cols() << std::endl;
    std::cout << "SOLUTION >>> " << std::endl;
    std::cout << simple_solution.transpose() << std::endl;

    // Eigen::MatrixXd sum_vector = simple_solution + 2 * kernel.col(0) + 2 * kernel.col(1);
    // std::cout << "SUM VECTOR >>> " << sum_vector << std::endl;

    double minimum_sum = std::numeric_limits<double>::max();
    for (int s = 0; s <= 7; s++) {
        for (int t = 0; t <= 7; t++) {
            Eigen::MatrixXd sum_vector = simple_solution + s * kernel.col(0) + t * kernel.col(1);
            if (contains_no_negatives_values(sum_vector)) {
                double new_sum = sum_matrix(sum_vector);
                minimum_sum    = std::min(minimum_sum, new_sum);
            }
        }
    }

    std::cout << "MIN SUM: " << minimum_sum << std::endl;
}
