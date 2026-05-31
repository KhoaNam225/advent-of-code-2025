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
std::vector<Edge> form_edges_from_junction_boxes(
    const std::vector<JunctionBox>& boxes);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage {} <input_file>", argv[0]);
        return 1;
    }

    std::string input_file         = argv[1];
    std::vector<std::string> lines = read_file_into_strings(input_file);

    std::vector<JunctionBox> junction_boxes =
        parse_junction_boxes_from_lines(lines);
    std::vector<Edge> edges = form_edges_from_junction_boxes(junction_boxes);

    CircuitGraph graph(edges);
    graph.build_graph();
    std::vector<Edge> minimum_spanning_tree =
        graph.build_minimum_spanning_tree();

    Edge last_edge = minimum_spanning_tree[minimum_spanning_tree.size() - 1];
    std::vector<JunctionBox> boxes = last_edge.get_all_boxes();
    JunctionBox box_1              = boxes[0];
    JunctionBox box_2              = boxes[1];

    std::cout << "Last edge added to the tree is " << last_edge << std::endl;
    std::cout << std::format("RESULT: {}\n", box_1.get_x() * box_2.get_x());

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

std::vector<Edge> form_edges_from_junction_boxes(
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
