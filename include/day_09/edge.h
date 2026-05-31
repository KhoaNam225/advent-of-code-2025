#ifndef EDGE_H
#define EDGE_H

#include <ostream>
#include <string>

#include "day_09/tile.h"

class Edge {
   private:
    Tile m_a;
    Tile m_b;
    double m_slope;
    double m_y_intercept;
    long long m_vector_x;
    long long m_vector_y;

   public:
    Edge(const Tile& vertex_a, const Tile& vertex_b);

    long long length() const;
    long long cross_product(const Edge& other) const;

    bool is_coincident_with(const Edge& other) const;
    bool is_horizontal() const;
    bool is_vertical() const;

    std::string to_string() const;

    friend std::ostream& operator<<(std::ostream& out, const Edge& edge);
};

#endif