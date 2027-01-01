#include <format>
#include <fstream>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

struct Node {
    std::string id;
    std::vector<Node*> adjacents{};
    bool visited              = false;
    int reachable_paths_count = 0;
};

void print_node(const Node& node) {
    std::cout << node.id << " -> ";
    for (std::size_t i = 0; i < node.adjacents.size(); i++) {
        std::cout << node.adjacents[i]->id;
        if (i != node.adjacents.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "\n";
}

std::vector<std::string> read_input_file_into_strings(const std::string& file_name) {
    std::vector<std::string> lines;
    std::string line;
    std::ifstream input_stream{file_name};

    if (!input_stream) {
        throw std::runtime_error(std::format("ERROR! Cannot read input file at path: {}", file_name));
    }

    while (std::getline(input_stream, line)) {
        lines.push_back(line);
    }

    return lines;
}

void parse_line_into_node(const std::string& line, std::unordered_map<std::string, Node>& map) {
    const std::regex node_pattern{"[A-Za-z]+"};
    std::vector<std::string> labels;

    for (std::sregex_iterator it{line.begin(), line.end(), node_pattern}, end; it != end; it++) {
        labels.push_back(it->str());
    }

    std::string src_node_id = labels[0];
    Node& src_node          = map.try_emplace(src_node_id, Node{.id = src_node_id}).first->second;

    for (std::size_t i = 1; i < labels.size(); i++) {
        std::string adj_id = labels[i];
        Node& adj_node     = map.try_emplace(adj_id, Node{.id = adj_id}).first->second;
        src_node.adjacents.push_back(&adj_node);
    }
}

void dfs(Node* start) {
    if (start->visited) return;

    start->visited = true;
    start->reachable_paths_count++;
    std::vector<Node*> neighbours = start->adjacents;

    for (Node* neighbour : neighbours) {
        dfs(neighbour);
    }

    start->visited = false;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0]) << std::endl;
        return 1;
    }

    std::cout << std::format("Input file received at path {}\n", argv[1]);
    std::vector<std::string> input_lines = read_input_file_into_strings(argv[1]);

    std::unordered_map<std::string, Node> node_map;
    for (const std::string& line : input_lines) {
        parse_line_into_node(line, node_map);
    }

    for (const auto& [key, value] : node_map) {
        print_node(value);
    }

    Node& start_node = node_map.at("you");
    dfs(&start_node);

    Node& end_node = node_map.at("out");
    std::cout << "RESULT: " << end_node.reachable_paths_count << std::endl;

    return 0;
}
