#include "day_05/interval.h"

#include <format>
#include <iostream>

Interval::Interval() {
    m_start = 0;
    m_end   = 0;
}

Interval::Interval(long start, long end) {
    if (end < start) {
        throw std::runtime_error(
            "ERROR! Initialising Interval object with end less than start "
            "value");
    }
    m_start = start;
    m_end   = end;
}

long Interval::get_start() const { return m_start; }
long Interval::get_end() const { return m_end; }
long Interval::length() const { return m_end - m_start + 1; }

bool Interval::contains(long value) const {
    return value >= m_start && value <= m_end;
}

bool Interval::overlaps(const Interval& other) const {
    if (other.m_end < m_start) return false;
    if (other.m_start > m_end) return false;

    return true;
}

bool Interval::is_consecutive_with(const Interval& other) const {
    if (other.m_start == m_end + 1) return true;
    if (other.m_end == m_start - 1) return true;

    return false;
}

bool Interval::operator==(const Interval& other) const {
    return other.m_start == m_start && other.m_end == m_end;
}

bool Interval::operator<(const Interval& other) const {
    return m_start < other.m_start;
}

Interval Interval::merge_with(const Interval& other) const {
    long new_start = m_start < other.m_start ? m_start : other.m_start;
    long new_end   = m_end > other.m_end ? m_end : other.m_end;

    return Interval(new_start, new_end);
}

std::ostream& operator<<(std::ostream& out, const Interval& interval) {
    out << std::format("[{}, {}]", interval.m_start, interval.m_end);
    return out;
}