#ifndef PRINT_H
#define PRINT_H

#include <iostream>
#include <string>
#include <vector>

template <typename T>
void print_matrix(const std::vector<std::vector<T>>& matrix) {
    for (const auto& row : matrix) {
        for (const auto& item : row) {
            std::cout << item << " ";
        }
        std::cout << "\n";
    }
}

template <typename T>
void print_matrix_with_delimiter(const std::vector<std::vector<T>>& matrix,
                                 std::string delimiter) {
    for (const auto& row : matrix) {
        for (const auto& item : row) {
            std::cout << item << delimiter;
        }
        std::cout << "\n";
    }
}
#endif