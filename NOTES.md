### How to compile with all warnings enabled and being treated as errors

Run the following command to compile your C/C++ code with all warnings enabled and treat them as errors:

```shell
g++ -std=c++20 -Wall -Weffc++ -Wextra -Wconversion -Wsign-conversion -Werror main.cpp
```

To enable debugging, add the `-g` flag to the above command.
