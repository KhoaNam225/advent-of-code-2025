#include "day_09/edge.h"

#include <cmath>
#include <limits>
#include <ostream>
#include <string>

#include "day_09/tile.h"

Edge::Edge(const Tile& vertex_a, const Tile& vertex_b)
    : m_a(vertex_a), m_b(vertex_b) {
    long long dx = m_a.get_x() - m_b.get_x();
    long long dy = m_a.get_y() - m_b.get_y();

    if (dx == 0) {
        m_slope       = std::numeric_limits<double>::infinity();
        m_y_intercept = std::numeric_limits<double>::quiet_NaN();
    } else {
        m_slope       = static_cast<double>(dy) / static_cast<double>(dx);
        m_y_intercept = m_a.get_y() - m_slope * m_a.get_x();
    }

    m_vector_x = dx;
    m_vector_y = dy;
}

long long Edge::length() const {
    long long dx  = m_a.get_x() - m_b.get_x();
    long long dy  = m_a.get_y() - m_b.get_y();

    double length = std::sqrt(dx * dx + dy * dy);
    return static_cast<long long>(length);
}

long long Edge::cross_product(const Edge& other) const {
    return m_vector_x * other.m_vector_y - m_vector_y * other.m_vector_x;
}

bool Edge::is_coincident_with(const Edge& other) const {
    if (is_horizontal() && other.is_horizontal() &&
        m_a.get_y() == other.m_a.get_y())
        return true;

    if (is_vertical() && other.is_vertical() &&
        m_a.get_x() == other.m_a.get_x())
        return true;

    return false;
}

bool Edge::is_horizontal() const { return m_a.get_y() == m_b.get_y(); }

bool Edge::is_vertical() const { return m_a.get_x() == m_b.get_x(); }

std::string Edge::to_string() const {
    std::string vertex_a_str = m_a.to_string();
    std::string vertex_b_str = m_b.to_string();

    return std::format("{} <---> {}", vertex_a_str, vertex_b_str);
}

std::ostream& operator<<(std::ostream& out, const Edge& edge) {
    out << edge.to_string();

    return out;
}