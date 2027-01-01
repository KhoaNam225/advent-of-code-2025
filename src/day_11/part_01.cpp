#include <format>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

std::vector<std::string> read_input_file_into_strings(const std::string& file_name) {
    std::vector<std::string> lines;
    std::string line;
    std::ifstream input_stream{file_name};

    if (!input_stream) {
        std::runtime_error(std::format("ERROR! Cannot read input file at path: {}", file_name));
    }

    while (std::getline(input_stream, line)) {
        lines.push_back(line);
    }

    return lines;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0]) << std::endl;
        return 1;
    }

    std::cout << std::format("Input file received at path {}\n", argv[1]);
    std::vector<std::string> input_lines = read_input_file_into_strings(argv[1]);

    for (const std::string& line : input_lines) {
        std::cout << line << "\n";
    }

    return 0;
}
