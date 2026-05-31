#ifndef TACHYON_MANIFOLD_H
#define TACHYON_MANIFOLD_H

#include <unordered_map>
#include <vector>

enum class ManifoldState { Empty, Splitter, Beam };

class TachyonManifold {
   private:
    int m_split_count;
    int m_quantum_timelines_count;
    std::unordered_map<std::string, long long> m_quantum_timelines_count_cache;
    std::vector<std::vector<ManifoldState>> m_original_matrix;
    std::vector<std::vector<ManifoldState>> m_simulated_matrix;

    void advance_one_simulation_step(int step_number);
    void split_beam(int row, int col);
    void advance_beam(int row, int col);

    long long advance_quantum_beam(int row, int col);
    std::string get_string_from_coordinate(int row, int col) const;

   public:
    TachyonManifold();
    TachyonManifold(const std::vector<std::string>& input_lines);

    std::string get_original_matrix_str() const;
    std::string get_simulated_matrix_str() const;

    int get_split_count() const;

    void run_full_simulation();

    long long run_full_quantum_simulation();
};

#endif