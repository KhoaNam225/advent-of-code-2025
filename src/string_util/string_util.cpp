#include "string_util/string_util.h"

#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> split_string_by_delimiter(const std::string& str,
                                                   char delimiter) {
    std::vector<std::string> parts;
    std::stringstream str_stream(str);
    std::string token;

    while (std::getline(str_stream, token, delimiter)) {
        if (token.size() > 0) {
            parts.push_back(token);
        }
    }

    return parts;
}