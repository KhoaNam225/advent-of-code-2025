#ifndef VECTOR_H
#define VECTOR_H

#include <ostream>
#include <string>

#include "tile.h"

class Vector {
   private:
    Tile m_start;
    Tile m_end;
    long long m_x;
    long long m_y;

   public:
    Tile get_start() const;
    Tile get_end() const;

    Vector(const Tile& start, const Tile& end);

    long long cross_product_with(const Vector& other) const;

    bool contains(const Tile& point) const;
    bool contains(const double x, const double y) const;

    bool is_intersected_with(const Tile& point)
        const;  // line intersect with point is weird, but... meh..
    bool is_intersected_with(const double x, const double y) const;
    bool is_intersected_with_line(const Vector& other) const;

    std::string to_string() const;

    friend std::ostream& operator<<(std::ostream& out, const Vector& vector);
};

#endif
