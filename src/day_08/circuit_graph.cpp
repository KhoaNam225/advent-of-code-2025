#include "day_08/circuit_graph.h"

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "day_08/edge.h"
#include "day_08/junction_box.h"

void connect_two_junction_boxes(
    std::unordered_map<std::string, std::vector<JunctionBox>>& graph,
    const JunctionBox& box_1, const JunctionBox& box_2) {
    std::string box_1_id = box_1.to_string();

    std::vector<JunctionBox> current_connected_boxes =
        graph.contains(box_1_id) ? graph.at(box_1_id)
                                 : std::vector<JunctionBox>{};

    current_connected_boxes.push_back(box_2);
    graph[box_1_id] = current_connected_boxes;
}

CircuitGraph::CircuitGraph(const std::vector<Edge>& edges) {
    std::unordered_set<std::string> added_boxes;

    for (const Edge& edge : edges) {
        std::vector<JunctionBox> all_boxes = edge.get_all_boxes();
        for (const JunctionBox& box : all_boxes) {
            std::string box_id = box.to_string();

            if (!added_boxes.contains(box_id)) {
                added_boxes.insert(box_id);
                m_junction_boxes.push_back(box);
            }
        }

        m_edges.push_back(edge);
    }
}

void CircuitGraph::build_graph() {
    if (m_edges.size() == 0) {
        throw std::runtime_error(
            "ERROR! Running build_graph() on an empty vector of edges");
    }

    for (const Edge& edge : m_edges) {
        std::vector<JunctionBox> all_boxes = edge.get_all_boxes();
        JunctionBox box_1                  = all_boxes[0];
        JunctionBox box_2                  = all_boxes[1];

        connect_two_junction_boxes(m_graph, box_1, box_2);
        connect_two_junction_boxes(m_graph, box_2, box_1);
    }

    std::cout << std::format(
        "Constructed graph with {} junction boxes and {} edges\n",
        m_junction_boxes.size(), m_edges.size());
}

std::string CircuitGraph::to_string() const {
    std::string graph_str;

    for (const JunctionBox& box : m_junction_boxes) {
        std::string box_id = box.to_string();
        std::cout << "Printing box_id" << box_id << "\n";
        std::vector<JunctionBox> connected_boxes = m_graph.at(box_id);

        graph_str += box_id + " --> {";
        for (const JunctionBox& connected_box : connected_boxes) {
            graph_str += connected_box.to_string() + ", ";
        }
        graph_str += "}\n";
    }

    return graph_str;
}

void CircuitGraph::depth_first_traverse_from(const JunctionBox& box,
                                             int component_id) {
    std::string box_id               = box.to_string();
    m_connected_component_of[box_id] = component_id;

    std::vector<JunctionBox> current_component_members =
        m_junction_boxes_of.contains(component_id)
            ? m_junction_boxes_of.at(component_id)
            : std::vector<JunctionBox>{};
    current_component_members.push_back(box);
    m_junction_boxes_of[component_id]              = current_component_members;

    std::vector<JunctionBox> other_connected_boxes = m_graph.at(box_id);
    for (const JunctionBox& connected_box : other_connected_boxes) {
        std::string connected_box_id = connected_box.to_string();

        if (!m_connected_component_of.contains(connected_box_id)) {
            depth_first_traverse_from(connected_box, component_id);
        }
    }
}

void CircuitGraph::run_connected_component_labelling() {
    int connected_component_id = 0;
    for (const JunctionBox& box : m_junction_boxes) {
        std::string box_id = box.to_string();

        if (!m_connected_component_of.contains(box_id)) {
            connected_component_id++;
            std::cout << std::format(
                "Found a new connected component, labelling it with {}\n",
                connected_component_id);
            depth_first_traverse_from(box, connected_component_id);
        }
    }

    std::cout << std::format(
        "Finished labelling connected components on {} junction boxes and {} "
        "edges, found {} components\n",
        m_junction_boxes.size(), m_edges.size(), connected_component_id);
}

int CircuitGraph::print_top_largest_components(int top_k) {
    std::vector<std::vector<int>> components_size;

    for (const auto& entry : m_junction_boxes_of) {
        int component_id                 = entry.first;
        std::vector<JunctionBox> members = entry.second;

        int size                         = static_cast<int>(members.size());
        components_size.push_back(std::vector<int>{component_id, size});
    }

    std::sort(components_size.begin(), components_size.end(),
              [](const std::vector<int>& a, const std::vector<int>& b) {
                  return a[1] > b[1];
              });

    int result = 1;
    std::cout << std::format("Top {} largest components with their size\n",
                             top_k);
    for (std::size_t i = 0; i < static_cast<std::size_t>(top_k); i++) {
        std::vector<int> component_size = components_size[i];

        int component_id                = component_size[0];
        int size                        = component_size[1];

        std::cout << std::format("Component ID: {}, size: {}\n", component_id,
                                 size);

        result *= size;
    }

    return result;
}

std::vector<Edge> CircuitGraph::build_minimum_spanning_tree() {
    std::unordered_set<std::string> unvisited_junction_boxes;
    for (const JunctionBox& box : m_junction_boxes) {
        unvisited_junction_boxes.insert(box.to_string());
    }

    std::vector<Edge> minimum_spanning_tree;
    std::vector<Edge> sorted_edges(m_edges.begin(), m_edges.end());
    std::sort(sorted_edges.begin(), sorted_edges.end());

    for (const Edge& edge : sorted_edges) {
        if (unvisited_junction_boxes.empty()) {
            break;
        }

        std::vector<JunctionBox> boxes = edge.get_all_boxes();

        JunctionBox box_1              = boxes[0];
        JunctionBox box_2              = boxes[1];
        std::string box_1_id           = box_1.to_string();
        std::string box_2_id           = box_2.to_string();

        if (unvisited_junction_boxes.contains(box_1_id) ||
            unvisited_junction_boxes.contains(box_2_id)) {
            std::cout << "Adding edge " << edge
                      << " to the minimum spanning tree...\n";
            minimum_spanning_tree.push_back(edge);
            unvisited_junction_boxes.erase(box_1_id);
            unvisited_junction_boxes.erase(box_2_id);
        }
    }

    std::cout << std::format(
        "Finished constructing minimum spanning tree with {} edges\n",
        minimum_spanning_tree.size());
    return minimum_spanning_tree;
}