#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "day_07/tachyon_manifold.h"
#include "io/file_reader.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0])
                  << std::endl;
        return 1;
    }

    std::string input_file_path    = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file_path);
    TachyonManifold tachyon        = TachyonManifold(lines);

    std::cout << "ORIGINAL TACHYON MANIFOLD" << std::endl;
    std::cout << tachyon.get_original_matrix_str() << std::endl;

    tachyon.run_full_simulation();

    std::cout << "SIMULATED TACHYON MANIFOLD" << std::endl;
    std::cout << tachyon.get_simulated_matrix_str() << std::endl;

    std::cout << std::format("Total split count: {}\n",
                             tachyon.get_split_count());

    return 0;
}