#include "day_08/edge.h"

#include <format>
#include <iostream>
#include <vector>

#include "day_08/junction_box.h"

Edge::Edge(const JunctionBox& box_1, const JunctionBox& box_2)
    : m_box_1(box_1), m_box_2(box_2) {
    m_length = box_1.distance_to(box_2);
}

std::vector<JunctionBox> Edge::get_all_boxes() const {
    std::vector<JunctionBox> boxes{m_box_1, m_box_2};

    return boxes;
}

std::ostream& operator<<(std::ostream& out, const Edge& edge) {
    out << std::format("{} -- {}", edge.m_box_1.to_string(),
                       edge.m_box_2.to_string());
    return out;
}

bool Edge::operator<(const Edge& other) const {
    return m_length < other.m_length;
}