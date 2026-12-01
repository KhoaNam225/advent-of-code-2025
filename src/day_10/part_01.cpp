#include <io/file_reader.h>

#include <format>
#include <iostream>
#include <regex>
#include <sstream>

std::vector<std::string> split_char(const std::string& str, char delimiter);
int read_light_diagrams(const std::string& line);
std::vector<int> read_buttons(const std::string& line);
std::string read_joltage_requirements(const std::string& line);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0]) << std::endl;
        return 1;
    }

    std::string file_name          = argv[1];
    std::vector<std::string> lines = read_file_into_strings(file_name);

    for (std::string line : lines) {
        std::vector<std::string> tokens = split_char(line, ' ');
        int light_diagram               = read_light_diagrams(line);

        std::cout << tokens[0] << " --> " << std::format("{:06b}", light_diagram) << std::endl;
        // std::string joltage_requirement  = read_joltage_requirements(line);
        std::vector<int> buttons = read_buttons(line);
        for (std::size_t i = 0; i < buttons.size(); i++) {
            std::cout << tokens[i + 1] << " --> " << std::format("{:06b}", buttons[i]) << std::endl;
        }
        // std::cout << light_diagram << " " << joltage_requirement << std::endl;

        // for (const std::string& button : buttons) {
        //     std::cout << button << " ";
        // }
        std::cout << std::endl;
    }

    return 0;
}

std::vector<std::string> split_char(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::istringstream stream(str);
    std::string token;

    while (std::getline(stream, token, delimiter)) {
        tokens.push_back(token);
    }

    return tokens;
}

int read_light_diagrams(const std::string& line) {
    std::vector<std::string> tokens = split_char(line, ' ');
    std::string diagram_str         = tokens[0];

    int light_diagram               = 0;
    for (std::size_t i = diagram_str.size() - 2; i >= 1; i--) {
        char light = diagram_str[i];
        if (light == '#') {
            int shift_distance = static_cast<int>(diagram_str.size() - 2 - i);
            light_diagram      = light_diagram | (1 << shift_distance);
        }
    }

    return light_diagram;
}

std::string read_joltage_requirements(const std::string& line) {
    std::vector<std::string> tokens = split_char(line, ' ');
    return tokens[tokens.size() - 1];
}

std::vector<int> read_buttons(const std::string& line) {
    std::vector<std::string> tokens = split_char(line, ' ');
    std::vector<int> buttons;

    int start = 1;
    int end   = static_cast<int>(tokens.size()) - 1;
    std::vector<std::string> buttons_str(tokens.begin() + start, tokens.begin() + end);

    std::regex number_pattern(R"(\d+)");
    for (const std::string& btn_str : buttons_str) {
        int btn = 0;
        for (std::sregex_iterator iter(btn_str.begin(), btn_str.end(), number_pattern), end; iter != end; iter++) {
            int number = std::stoi(iter->str());
            btn        = btn | (1 << number);
        }
        buttons.push_back(btn);
    }
    return buttons;
}
