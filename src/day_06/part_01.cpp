#include <algorithm>
#include <format>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

#include "io/file_reader.h"
#include "matrix_util/matrix_util.h"
#include "string_util/string_util.h"

long long evaluate_math_problems(
    const std::vector<std::vector<std::string>>& expressions_matrix);
long long evaluate_single_math_problem(
    const std::vector<std::string>& expression);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0])
                  << std::endl;
        return 1;
    }

    std::string input_file         = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file);

    std::vector<std::vector<std::string>> parts_matrix;
    parts_matrix.reserve(lines.size());
    for (const std::string& line : lines) {
        std::vector<std::string> parts = split_string_by_delimiter(line, ' ');
        parts_matrix.push_back(parts);
    }

    std::vector<std::vector<std::string>> problems_expressions =
        transpose_matrix(parts_matrix);

    long long result = evaluate_math_problems(problems_expressions);
    std::cout << std::format("Evaluated {} math problems\n",
                             problems_expressions.size());
    std::cout << std::format("Result: {}\n", result);
    return 0;
}

long long evaluate_math_problems(
    const std::vector<std::vector<std::string>>& expressions_matrix) {
    std::vector<long long> individual_problem_result;
    individual_problem_result.reserve(expressions_matrix.size());

    for (const std::vector<std::string>& problem : expressions_matrix) {
        long long result = evaluate_single_math_problem(problem);
        individual_problem_result.push_back(result);

        for (const std::string& operand : problem) {
            std::cout << operand << " ";
        }

        std::cout << std::format(" = {}", result) << std::endl;
    }

    return std::accumulate(individual_problem_result.begin(),
                           individual_problem_result.end(), 0LL);
}

long long evaluate_single_math_problem(
    const std::vector<std::string>& expression) {
    if (expression.size() <= 3) {
        throw std::runtime_error(
            "Evaluating expression with less than 3 parts");
    }

    size_t operands_count = expression.size() - 1;
    std::string op        = expression[expression.size() - 1];
    std::vector<long long> operands(operands_count);
    std::transform(
        expression.begin(), expression.end() - 1, operands.begin(),
        [](const std::string& operand_str) { return std::stoll(operand_str); });

    long long accumulated_result = 0;
    long long initial_value      = op == "*" ? 1 : 0;
    accumulated_result =
        std::accumulate(operands.begin(), operands.end(), initial_value,
                        [op](long long acc, long long curr) {
                            if (op == "*") {
                                return acc * curr;
                            }

                            if (op == "+") {
                                return acc + curr;
                            }

                            throw std::runtime_error(std::format(
                                "Unrecognised operator of type {}", op));
                        });
    return accumulated_result;
}