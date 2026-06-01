#include "day_09/vector.h"

#include <algorithm>
#include <format>
#include <ostream>
#include <string>

#include "day_09/tile.h"

Vector::Vector(const Tile& start, const Tile& end)
    : m_start(start), m_end(end) {
    m_x = end.get_x() - start.get_x();
    m_y = end.get_y() - start.get_y();
}

Tile Vector::get_end() const { return m_end; }
Tile Vector::get_start() const { return m_start; }

std::string Vector::to_string() const {
    return std::format("Start: {} -> End: {} = Vector: [{}, {}]",
                       m_start.to_string(), m_end.to_string(), m_x, m_y);
}

long long Vector::cross_product_with(const Vector& other) const {
    return m_x * other.m_y - m_y * other.m_x;
}

bool Vector::contains(const Tile& point) const {
    auto [vector_x_start, vector_x_end] =
        std::minmax({m_start.get_x(), m_end.get_x()});
    auto [vector_y_start, vector_y_end] =
        std::minmax({m_start.get_y(), m_end.get_y()});

    bool same_x =
        point.get_x() == m_start.get_x() && m_start.get_x() == m_end.get_x();
    bool same_y =
        point.get_y() == m_start.get_y() && m_start.get_y() == m_end.get_y();

    bool x_in_range =
        point.get_x() >= vector_x_start && point.get_x() <= vector_x_end;
    bool y_in_range =
        point.get_y() >= vector_y_start && point.get_y() <= vector_y_end;

    if (same_x && y_in_range) return true;
    if (same_y && x_in_range) return true;

    return false;
}

bool Vector::contains(const double x, const double y) const {
    auto [vector_x_start, vector_x_end] =
        std::minmax({m_start.get_x(), m_end.get_x()});
    auto [vector_y_start, vector_y_end] =
        std::minmax({m_start.get_y(), m_end.get_y()});

    bool same_x     = x == m_start.get_x() && m_start.get_x() == m_end.get_x();
    bool same_y     = y == m_start.get_y() && m_start.get_y() == m_end.get_y();

    bool x_in_range = x >= vector_x_start && x <= vector_x_end;
    bool y_in_range = y >= vector_y_start && y <= vector_y_end;

    if (same_x && y_in_range) return true;
    if (same_y && x_in_range) return true;

    return false;
}

bool Vector::is_intersected_with(const Tile& point) const {
    auto [vector_x_start, vector_x_end] =
        std::minmax({m_start.get_x(), m_end.get_x()});
    auto [vector_y_start, vector_y_end] =
        std::minmax({m_start.get_y(), m_end.get_y()});

    if (vector_y_start == vector_y_end) return false;

    if (point.get_y() < vector_y_start || point.get_y() > vector_y_end)
        return false;

    if (vector_x_start < point.get_x())
        return false;  // Because the line is only vertical or horizontal

    return true;
}

bool Vector::is_intersected_with(const double x, const double y) const {
    auto [vector_x_start, vector_x_end] =
        std::minmax({m_start.get_x(), m_end.get_x()});
    auto [vector_y_start, vector_y_end] =
        std::minmax({m_start.get_y(), m_end.get_y()});

    if (vector_y_start == vector_y_end) return false;

    if (y < vector_y_start || y > vector_y_end) return false;

    if (vector_x_start < x)
        return false;  // Because the line is only vertical or horizontal

    return true;
}

bool Vector::is_intersected_with_line(const Vector& other) const {
    const Tile start       = m_start;
    const Tile end         = m_end;
    const Tile other_start = other.get_start();
    const Tile other_end   = other.get_end();

    int orientation_1      = orientation(start, end, other_start);
    int orientation_2      = orientation(start, end, other_end);
    int orientation_3      = orientation(other_start, other_end, start);
    int orientation_4      = orientation(other_start, other_end, end);

    if (orientation_1 == ORIENTATION_CL || orientation_2 == ORIENTATION_CL ||
        orientation_3 == ORIENTATION_CL || orientation_4 == ORIENTATION_CL)
        return false;

    return orientation_1 != orientation_2 && orientation_3 != orientation_4;
}

std::ostream& operator<<(std::ostream& out, const Vector& vector) {
    out << vector.to_string();
    return out;
}
