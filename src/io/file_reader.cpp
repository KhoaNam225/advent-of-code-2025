#include "io/file_reader.h"

#include <fstream>
#include <stdexcept>

std::vector<std::string> read_file_into_strings(const std::string& file_name) {
    std::vector<std::string> lines;
    std::ifstream            input_file_stream{file_name};
    std::string              line;

    if (!input_file_stream) {
        throw std::runtime_error("Failed to open a file at path: " + file_name);
    }

    while (std::getline(input_file_stream, line)) {
        lines.push_back(line);
    }

    return lines;
}
