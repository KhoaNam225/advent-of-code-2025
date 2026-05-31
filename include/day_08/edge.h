#ifndef EDGE_H
#define EDGE_H

#include <iostream>

#include "day_08/junction_box.h"

class Edge {
   private:
    JunctionBox m_box_1;
    JunctionBox m_box_2;
    double m_length;

   public:
    Edge(const JunctionBox& box_1, const JunctionBox& box_2);

    std::vector<JunctionBox> get_all_boxes() const;

    friend std::ostream& operator<<(std::ostream& out, const Edge& edge);
    bool operator<(const Edge& other) const;
};

#endif