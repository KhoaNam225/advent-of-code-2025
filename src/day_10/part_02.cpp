#include <io/file_reader.h>

#include <Eigen/Core>
#include <Eigen/Dense>
#include <Eigen/LU>
#include <Eigen/QR>
#include <cmath>
#include <format>
#include <iostream>
#include <regex>
#include <stdexcept>

std::vector<std::vector<int>> get_buttons(const std::string& line);
std::vector<double> get_joltage(const std::string& line);
Eigen::MatrixXd build_buttons_matrix(const std::vector<std::vector<int>>& buttons, const std::vector<double>& joltage);
std::pair<Eigen::MatrixXd, Eigen::MatrixXd> solve_matrix(const Eigen::MatrixXd& src_matrix,
                                                         const Eigen::MatrixXd& target_matrix);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0]) << std::endl;
        return 1;
    }

    std::string file_name          = argv[1];
    std::vector<std::string> lines = read_file_into_strings(file_name);

    for (const std::string& line : lines) {
        std::vector<std::vector<int>> buttons = get_buttons(line);
        std::vector<double> joltage           = get_joltage(line);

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

        Eigen::MatrixXd button_matrix = build_buttons_matrix(buttons, joltage);
        Eigen::VectorXd target_matrix =
            Eigen::Map<const Eigen::VectorXd>(joltage.data(), static_cast<int>(joltage.size()));
        std::cout << "SOURCE MATRIX >>> \n" << button_matrix << std::endl << std::endl;
        std::cout << "TARGET MATRIX >>> \n" << target_matrix << std::endl << std::endl;

        auto [kernel, simple_solution] = solve_matrix(button_matrix, target_matrix);
        std::cout << "Kernel >>> \n" << kernel << std::endl << std::endl;
        std::cout << "Simple solution >>> \n" << simple_solution << std::endl << std::endl;
    }
    // Eigen::MatrixXd A(4, 6);
    // Eigen::MatrixXd b(4, 1);

    // A << 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 0;
    // b << 3, 5, 4, 7;

    // Eigen::ColPivHouseholderQR<Eigen::MatrixXd> qr = A.colPivHouseholderQr();
    // Eigen::FullPivLU full_pivot                    = A.fullPivLu();
    // Eigen::MatrixXd kernel                         = full_pivot.kernel();
    // Eigen::MatrixXd simple_solution                = qr.solve(b);

    // std::cout << A << std::endl;
    // std::cout << "KERNEL >>> " << std::endl;
    // std::cout << kernel << std::endl;
    // std::cout << "RANK: " << kernel.cols() << std::endl;
    // std::cout << "SOLUTION >>> " << std::endl;
    // std::cout << simple_solution.transpose() << std::endl;
    // std::cout << "residual = " << (A * simple_solution - b).norm() << '\n';

    // std::cout << kernel.row(0) << std::endl;
    // std::cout << kernel.col(0) << std::endl;

    // int col_sum = 0;
    // for (double val : kernel.col(0)) {
    //     col_sum += static_cast<int>(std::round(val));
    // }
    // std::cout << col_sum << std::endl;
    //

    return 0;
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
