#ifndef TILE_H
#define TILE_H

#include <ostream>
#include <string>

constexpr int ORIENTATION_CCW = 1;
constexpr int ORIENTATION_CW  = 2;
constexpr int ORIENTATION_CL  = 0;

class Tile {
   private:
    int m_x;
    int m_y;

   public:
    Tile();
    Tile(int x, int y);

    int get_x() const;
    int get_y() const;

    bool is_same(const Tile& other) const;

    long long rectangle_area_with(const Tile& other) const;

    std::string to_string() const;

    friend std::ostream& operator<<(std::ostream& out, const Tile& tile);
};

int orientation(const Tile& a, const Tile& b, const Tile& c);
#endif