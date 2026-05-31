#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "io/file_reader.h"

constexpr int MAX_DISTANCE = 100;

struct Command {
    char direction;
    int steps;
};

Command decode_rotation_command(const std::string& command);
int execute_command(int current_position, const Command& command,
                    int max_distance);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file_name>\n";

        return 1;
    }

    std::string input_file         = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file);

    std::vector<Command> commands;
    commands.reserve(lines.size());
    for (const std::string& line : lines) {
        Command cmd = decode_rotation_command(line);
        commands.push_back(cmd);
    }

    int position   = 50;
    int zero_count = 0;
    for (const Command& cmd : commands) {
        position = execute_command(position, cmd, MAX_DISTANCE);
        if (position == 0) {
            zero_count++;
        }
    }

    std::cout << "Zero count is: " << zero_count << '\n';

    return 0;
}

Command decode_rotation_command(const std::string& command) {
    std::stringstream command_sstream(command);

    char direction = '0';
    int steps      = 0;

    command_sstream >> direction >> steps;

    return {direction, steps};
}

int execute_command(int current_position, const Command& command,
                    int max_distance) {
    if (command.direction == 'L') {
        current_position -= command.steps;
    } else if (command.direction == 'R') {
        current_position += command.steps;
    } else {
        throw std::runtime_error("Unrecognized direction: " +
                                 std::string(1, command.direction));
    }

    current_position = current_position % max_distance;
    if (current_position < 0) {
        current_position += max_distance;
    }

    return current_position;
}