#include <iostream>
#include <vector>

#include "day_09/tile.h"
#include "day_09/vector.h"
#include "io/file_reader.h"
#include "string_util/string_util.h"

Tile parse_line_into_tile(const std::string& line);
std::vector<Tile> get_rectangle_vertices(const Tile& a, const Tile& b);
std::vector<Vector> get_rectangle_edges(const Tile& a, const Tile& b);
bool is_inside_polygon(const std::vector<Vector>& polygon,
                       const Tile& point_to_check);
bool is_cutting_polygon(const std::vector<Vector>& polygon,
                        const std::vector<Vector>& rectangle);
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << std::format("Usage: {} <input_file>", argv[0])
                  << std::endl;
        return 1;
    }

    std::string file_name          = argv[1];
    std::vector<std::string> lines = read_file_into_strings(file_name);

    std::vector<Tile> tiles;
    tiles.reserve(lines.size());
    for (const std::string& line : lines) {
        Tile tile = parse_line_into_tile(line);
        tiles.push_back(tile);
    }

    std::vector<Vector> main_vectors;
    main_vectors.reserve(tiles.size());

    for (std::size_t i = 0; i < tiles.size(); i++) {
        const Tile& vertex_a = tiles[i];
        const Tile& vertex_b = tiles[(i + 1) % tiles.size()];

        Vector new_vector(vertex_a, vertex_b);
        main_vectors.push_back(new_vector);
    }

    std::cout << "MAIN VECTORS" << std::endl;
    for (const Vector& vector : main_vectors) {
        std::cout << vector << "\n";
    }
    std::cout << std::endl;

    std::cout << "FINDING LARGEST RECTANGLES" << std::endl;
    long long max_area = 0;
    for (std::size_t i = 0; i < tiles.size() - 1; i++) {
        for (std::size_t j = i + 1; j < tiles.size(); j++) {
            Tile a = tiles[i];
            Tile b = tiles[j];

            std::cout << std::format("Checking rectangle {} <---> {}\n",
                                     a.to_string(), b.to_string());

            std::vector<Tile> rectangle_vertices = get_rectangle_vertices(a, b);
            bool valid_rect                      = true;

            for (const Tile& vertex : rectangle_vertices) {
                bool inside_polygon = is_inside_polygon(main_vectors, vertex);

                if (!inside_polygon) {
                    valid_rect = false;
                    break;
                }
            }

            if (valid_rect) {
                std::vector<Vector> rect_edges = get_rectangle_edges(a, b);
                bool cutting_polygon =
                    is_cutting_polygon(main_vectors, rect_edges);

                if (cutting_polygon) {
                    valid_rect = false;
                }
            }

            if (valid_rect) {
                long long area = a.rectangle_area_with(b);
                max_area       = max_area < area ? area : max_area;
                std::cout << std::format("==> VALID rectangle with area {}\n",
                                         area);
            } else {
                std::cout << std::format("==> INVALID rectangle\n");
            }

            std::cout << std::endl;
        }
    }

    std::cout << std::format("LARGEST RECTANGLE FOUND WITH AREA: {}", max_area)
              << std::endl;
    return 0;
}

Tile parse_line_into_tile(const std::string& line) {
    std::vector<std::string> parts = split_string_by_delimiter(line, ',');
    int x                          = std::stoi(parts[0]);
    int y                          = std::stoi(parts[1]);
    Tile tile                      = Tile(x, y);

    return tile;
}

std::vector<Tile> get_rectangle_vertices(const Tile& a, const Tile& b) {
    if (a.get_x() == b.get_x() || a.get_y() == b.get_y()) {
        return {a, b};
    }

    Tile third_point(a.get_x(), b.get_y());
    Tile fourth_point(b.get_x(), a.get_y());

    return {a, b, third_point, fourth_point};
}

bool is_inside_polygon(const std::vector<Vector>& polygon,
                       const Tile& point_to_check) {
    int intersect_line = 0;
    for (const Vector& poly_vector : polygon) {
        if (poly_vector.contains(point_to_check)) return true;

        if (poly_vector.is_intersected_with(point_to_check)) intersect_line++;
    }
    std::cout << std::format("Point {} intersects with {} lines\n",
                             point_to_check.to_string(), intersect_line);

    return intersect_line % 2 == 1;
}

bool is_cutting_polygon(const std::vector<Vector>& polygon,
                        const std::vector<Vector>& rectangle) {
    for (const Vector& rect_edge : rectangle) {
        for (const Vector& polygon_edge : polygon) {
            if (rect_edge.is_intersected_with_line(polygon_edge)) {
                std::cout << std::format("{} intersects with {}",
                                         rect_edge.to_string(),
                                         polygon_edge.to_string());
                return true;
            }
        }
    }

    return false;
}

std::vector<Vector> get_rectangle_edges(const Tile& a, const Tile& b) {
    std::vector<Vector> edges;
    edges.reserve(4);
    if (a.get_x() == b.get_x() || a.get_y() == b.get_y()) {
        edges.push_back(Vector(a, b));
        return edges;
    }

    Tile third_point(a.get_x(), b.get_y());
    Tile fourth_point(b.get_x(), a.get_y());

    edges.push_back(Vector(a, third_point));
    edges.push_back(Vector(third_point, b));
    edges.push_back(Vector(fourth_point, a));
    edges.push_back(Vector(fourth_point, b));

    return edges;
}