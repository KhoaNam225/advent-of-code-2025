#ifndef CIRCUIT_GRAPH_H
#define CIRCUIT_GRAPH_H

#include <string>
#include <unordered_map>
#include <vector>

#include "day_08/edge.h"
#include "day_08/junction_box.h"

class CircuitGraph {
   private:
    std::vector<JunctionBox> m_junction_boxes;
    std::vector<Edge> m_edges;

    std::unordered_map<std::string, std::vector<JunctionBox>> m_graph;

    std::unordered_map<std::string, int> m_connected_component_of;

    std::unordered_map<int, std::vector<JunctionBox>> m_junction_boxes_of;

    void depth_first_traverse_from(const JunctionBox& box, int component_id);

   public:
    CircuitGraph(const std::vector<Edge>& edges);

    void build_graph();

    void run_connected_component_labelling();

    int print_top_largest_components(int top_k);

    std::vector<Edge> build_minimum_spanning_tree();

    std::string to_string() const;
};

#endif