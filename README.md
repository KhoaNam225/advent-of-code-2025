# Advent of Code 2025

Solutions to [Advent of Code 2025](https://adventofcode.com/2025) written in C++20.

Each day's solution lives under `src/day_XX/`, with shared utilities in `src/io/`, `src/string_util/`, and `src/matrix_util/`. Header files are in the corresponding `include/` subdirectories. Puzzle inputs are stored under `input/day_XX/`.

---

### How to compile with all warnings enabled and being treated as errors

Run the following command to compile your C/C++ code with all warnings enabled and treat them as errors:

```shell
g++ -std=c++20 -Wall -Weffc++ -Wextra -Wconversion -Wsign-conversion -Werror main.cpp
```

To enable debugging, add the `-g` flag to the above command.
