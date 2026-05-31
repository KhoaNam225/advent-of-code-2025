#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "day_08/circuit_graph.h"
#include "day_08/edge.h"
#include "day_08/junction_box.h"
#include "io/file_reader.h"
#include "string_util/string_util.h"

std::vector<JunctionBox> parse_junction_boxes_from_lines(
    const std::vector<std::string>& lines);
std::vector<Edge> from_edges_from_junction_boxes(
    const std::vector<JunctionBox>& boxes);
std::vector<Edge> get_top_shortest_edges(std::vector<Edge>& edges, int top_k);

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cout << std::format("Usage {} <input_file> <merge_count>",
                                 argv[0]);
        return 1;
    }

    std::string input_file         = argv[1];
    int merge_count                = std::stoi(argv[2]);
    std::vector<std::string> lines = read_file_into_strings(input_file);

    std::vector<JunctionBox> junction_boxes =
        parse_junction_boxes_from_lines(lines);
    std::vector<Edge> edges = from_edges_from_junction_boxes(junction_boxes);
    std::vector<Edge> top_shortest_edges =
        get_top_shortest_edges(edges, merge_count);

    CircuitGraph graph(top_shortest_edges);
    graph.build_graph();
    graph.run_connected_component_labelling();
    int result = graph.print_top_largest_components(3);

    std::cout << "Result: " << result << std::endl;
    return 0;
}

std::vector<JunctionBox> parse_junction_boxes_from_lines(
    const std::vector<std::string>& lines) {
    std::vector<JunctionBox> junction_boxes;
    junction_boxes.reserve(lines.size());

    for (const std::string& line : lines) {
        std::vector<std::string> coordinate_str =
            split_string_by_delimiter(line, ',');

        int x = std::stoi(coordinate_str[0]);
        int y = std::stoi(coordinate_str[1]);
        int z = std::stoi(coordinate_str[2]);

        JunctionBox junction_box(x, y, z);
        junction_boxes.push_back(junction_box);
    }

    return junction_boxes;
}

std::vector<Edge> from_edges_from_junction_boxes(
    const std::vector<JunctionBox>& junction_boxes) {
    std::vector<Edge> edges;
    edges.reserve(junction_boxes.size() * (junction_boxes.size() - 1));

    for (std::size_t i = 0; i < junction_boxes.size(); i++) {
        for (std::size_t j = i + 1; j < junction_boxes.size(); j++) {
            Edge edge(junction_boxes[i], junction_boxes[j]);
            edges.push_back(edge);
        }
    }

    return edges;
}

std::vector<Edge> get_top_shortest_edges(std::vector<Edge>& edges, int top_k) {
    std::sort(edges.begin(), edges.end());

    std::vector<Edge> top_shortest_edges;
    top_shortest_edges.reserve(static_cast<std::size_t>(top_k));

    for (std::size_t i = 0;
         i < std::min(edges.size(), static_cast<std::size_t>(top_k)); i++) {
        top_shortest_edges.push_back(edges[i]);
    }

    return top_shortest_edges;
}