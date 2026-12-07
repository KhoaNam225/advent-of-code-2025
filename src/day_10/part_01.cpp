#include <io/file_reader.h>

#include <format>
#include <iostream>
#include <queue>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

std::vector<std::string> split_char(const std::string& str, char delimiter);
int read_light_diagrams(const std::string& line);
std::vector<int> read_buttons(const std::string& line, int diagram_length);
int press_button(int light_diagram, int button);
int breadth_first_search(int target_diagram, std::unordered_map<int, int> map, std::queue<int> queue,
                         std::vector<int> buttons);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0]) << std::endl;
        return 1;
    }

    std::string file_name          = argv[1];
    std::vector<std::string> lines = read_file_into_strings(file_name);

    int total_steps                = 0;
    for (std::string line : lines) {
        std::vector<std::string> tokens = split_char(line, ' ');
        int target_light_diagram        = read_light_diagrams(line);

        int diagram_length              = static_cast<int>(tokens[0].size()) - 2;
        std::vector<int> buttons        = read_buttons(line, diagram_length);

        std::cout << tokens[0] << " --> " << std::format("{:0{}b}", target_light_diagram, diagram_length) << std::endl;
        for (std::size_t i = 0; i < buttons.size(); i++) {
            std::cout << tokens[i + 1] << " --> " << std::format("{:0{}b}", buttons[i], diagram_length) << std::endl;
        }

        std::unordered_map<int, int> map;
        std::queue<int> queue;

        map[0] = 0;
        queue.push(0);
        int steps = breadth_first_search(target_light_diagram, map, queue, buttons);
        total_steps += steps;
        std::cout << std::format("RESULT: {}", steps) << std::endl;
        std::cout << std::endl;
    }

    std::cout << std::format("RESULT: {}", total_steps) << std::endl;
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

std::vector<int> read_buttons(const std::string& line, int length) {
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
            btn        = btn | (1 << (length - 1 - number));
        }
        buttons.push_back(btn);
    }
    return buttons;
}

int press_button(int light_diagram, int button) { return light_diagram ^ button; }

int breadth_first_search(int target_diagram, std::unordered_map<int, int> map, std::queue<int> queue,
                         std::vector<int> buttons) {
    if (queue.empty()) {
        throw std::invalid_argument("queue is empty while traversing the light diagram state");
    }

    while (!queue.empty()) {
        int src_diagram = queue.front();
        queue.pop();

        if (src_diagram == target_diagram) return map[src_diagram];

        int current_distance = map[src_diagram];
        for (int btn : buttons) {
            int new_diagram = press_button(src_diagram, btn);
            if (!map.contains(new_diagram)) {
                map[new_diagram] = current_distance + 1;
                queue.push(new_diagram);
            }
        }
    }

    return -1;
}
