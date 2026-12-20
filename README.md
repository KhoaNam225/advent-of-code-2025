# Advent of Code 2025

Solutions to [Advent of Code 2025](https://adventofcode.com/2025) written in C++20.

Each day's solution lives under `src/day_XX/`, with shared utilities in `src/io/`, `src/string_util/`, and `src/matrix_util/`. Header files are in the corresponding `include/` subdirectories. Puzzle inputs are stored under `input/day_XX/`.

---

### Setup

[Eigen](https://eigen.tuxfamily.org) is vendored as a git submodule in `third_party/eigen`. A plain `git clone` leaves that directory empty, so clone with submodules:

```shell
git clone --recurse-submodules <repo-url>
```

If you already cloned the repo, fetch the submodule with:

```shell
git submodule update --init --depth 1 third_party/eigen
```

---

### How to compile with all warnings enabled and being treated as errors

Run the following command from the project root to compile your C/C++ code with all warnings enabled and treat them as errors. Replace `day_XX/part_YY.cpp` with the solution you want to build:

```shell
g++ -std=c++20 -Wall -Weffc++ -Wextra -Wconversion -Wsign-conversion -Werror \
    -Iinclude \
    -isystem third_party/eigen \
    src/day_XX/part_YY.cpp \
    src/io/file_reader.cpp \
    src/string_util/string_util.cpp \
    -o day_XX_part_YY
```

- `-Iinclude` adds the `include/` directory to the header search path, so headers such as `"io/file_reader.h"` and `"string_util/string_util.h"` resolve.
- `-isystem third_party/eigen` makes `#include <Eigen/...>` resolve to the Eigen submodule (see Setup).
- `src/io/file_reader.cpp` and `src/string_util/string_util.cpp` are the shared utility implementations. Link them in with every solution that uses them.
- Days with their own helper sources (for example `src/day_08/` or `src/day_09/`) also need those `.cpp` files added to the command.
- `matrix_util` and `display` are header-only, so they need no extra source files.

To enable debugging, add the `-g` flag to the above command.
