#include "day_08/junction_box.h"

#include <cmath>
#include <format>
#include <iostream>
#include <string>

JunctionBox::JunctionBox() {
    m_x = 0;
    m_y = 0;
    m_z = 0;
}

JunctionBox::JunctionBox(int x, int y, int z) {
    m_x = x;
    m_y = y;
    m_z = z;
}

int JunctionBox::get_x() const { return m_x; }

int JunctionBox::get_y() const { return m_y; }

int JunctionBox::get_z() const { return m_z; }

double JunctionBox::distance_to(const JunctionBox& other) const {
    double dx = m_x - other.m_x;
    double dy = m_y - other.m_y;
    double dz = m_z - other.m_z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

std::string JunctionBox::to_string() const {
    return std::format("[{}, {}, {}]", m_x, m_y, m_z);
}

std::ostream& operator<<(std::ostream& out, const JunctionBox& junction_box) {
    out << std::format("[{}, {}, {}]", junction_box.m_x, junction_box.m_y,
                       junction_box.m_z);

    return out;
}