#include <cmath>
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

struct State {
    int current_position;
    int zero_count;
};

Command decode_rotation_command(const std::string& command);
State execute_command(const State& current_position, const Command& command,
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

    State current_state{50, 0};
    for (const Command& cmd : commands) {
        current_state = execute_command(current_state, cmd, MAX_DISTANCE);
    }

    std::cout << "Zero count is: " << current_state.zero_count << '\n';

    return 0;
}

Command decode_rotation_command(const std::string& command) {
    std::stringstream command_sstream(command);

    char direction = '0';
    int steps      = 0;

    command_sstream >> direction >> steps;

    return {direction, steps};
}

State execute_command(const State& current_state, const Command& command,
                      int max_distance) {
    int current_position = current_state.current_position;
    int new_position     = current_position;
    int loop_count       = command.steps / max_distance;
    int actual_steps     = command.steps % max_distance;

    if (command.direction == 'L') {
        new_position -= actual_steps;
    } else if (command.direction == 'R') {
        new_position += actual_steps;
    } else {
        throw std::runtime_error("Unrecognized direction: " +
                                 std::string(1, command.direction));
    }

    if (new_position == 0) {
        loop_count++;
        return {new_position, loop_count + current_state.zero_count};
    }

    // If the prev position and the new position are on the other sides of zero
    // then we know that we have passed zero
    if (current_position * new_position < 0) {
        loop_count++;
    }

    loop_count += std::abs(new_position / max_distance);
    new_position = new_position % max_distance;

    if (new_position < 0) {
        new_position += max_distance;
    }

    return {new_position, loop_count + current_state.zero_count};
}