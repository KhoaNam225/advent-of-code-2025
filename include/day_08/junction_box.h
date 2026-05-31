#ifndef JUNCTION_BOX_H
#define JUNCTION_BOX_H

#include <iostream>
#include <string>

class JunctionBox {
   private:
    int m_x;
    int m_y;
    int m_z;

   public:
    JunctionBox();
    JunctionBox(int x, int y, int z);

    int get_x() const;
    int get_y() const;
    int get_z() const;

    std::string to_string() const;

    double distance_to(const JunctionBox& other) const;

    friend std::ostream& operator<<(std::ostream& out,
                                    const JunctionBox& junction_box);
};

#endif