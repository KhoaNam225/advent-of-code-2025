#include "day_09/tile.h"

#include <cmath>
#include <format>
#include <iostream>
#include <string>

Tile::Tile() {
    m_x = 0;
    m_y = 0;
}

Tile::Tile(int x, int y) {
    m_x = x;
    m_y = y;
}

int Tile::get_x() const { return m_x; }
int Tile::get_y() const { return m_y; }

bool Tile::is_same(const Tile& other) const {
    return m_x == other.m_x && m_y == other.m_y;
}

long long Tile::rectangle_area_with(const Tile& other) const {
    long long dx = std::abs(m_x - other.m_x) + 1;
    long long dy = std::abs(m_y - other.m_y) + 1;

    return dx * dy;
}

std::string Tile::to_string() const {
    return std::format("[{}, {}]", m_x, m_y);
}

std::ostream& operator<<(std::ostream& out, const Tile& tile) {
    out << tile.to_string();
    return out;
}

int orientation(const Tile& a, const Tile& b, const Tile& c) {
    long orientation_val = (b.get_x() - a.get_x()) * (c.get_y() - a.get_y()) -
                           (b.get_y() - a.get_y()) * (c.get_x() - a.get_x());

    if (orientation_val == 0) return ORIENTATION_CL;

    if (orientation_val < 0) return ORIENTATION_CCW;

    return ORIENTATION_CW;
}