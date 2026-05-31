#include "day_07/tachyon_manifold.h"

#include <format>
#include <iostream>
#include <string>
#include <vector>

TachyonManifold::TachyonManifold() {
    m_split_count             = 0;
    m_quantum_timelines_count = 0;
    m_original_matrix         = std::vector<std::vector<ManifoldState>>(0);
    m_simulated_matrix        = std::vector<std::vector<ManifoldState>>(0);
}

TachyonManifold::TachyonManifold(const std::vector<std::string>& lines) {
    std::size_t rows          = lines.size();
    std::size_t cols          = lines[0].size();

    m_split_count             = 0;
    m_quantum_timelines_count = 0;
    m_original_matrix         = std::vector<std::vector<ManifoldState>>(
        rows, std::vector<ManifoldState>(cols, ManifoldState::Empty));

    for (std::size_t row = 0; row < rows; row++) {
        std::string line = lines[row];
        for (std::size_t col = 0; col < cols; col++) {
            char c = line[col];
            if (c == '.') {
                m_original_matrix[row][col] = ManifoldState::Empty;
            } else if (c == '^') {
                m_original_matrix[row][col] = ManifoldState::Splitter;
            } else if (c == '|' || c == 'S') {
                m_original_matrix[row][col] = ManifoldState::Beam;
            }
        }
    }
    m_simulated_matrix =
        std::vector<std::vector<ManifoldState>>(m_original_matrix);
}

std::string TachyonManifold::get_original_matrix_str() const {
    std::size_t rows = m_original_matrix.size();
    std::size_t cols = m_original_matrix[0].size();

    std::string matrix_str;
    matrix_str.reserve(rows * cols);

    for (std::size_t row = 0; row < rows; row++) {
        for (std::size_t col = 0; col < cols; col++) {
            ManifoldState state = m_original_matrix[row][col];
            switch (state) {
                case ManifoldState::Empty:
                    matrix_str += '.';
                    break;

                case ManifoldState::Splitter:
                    matrix_str += '^';
                    break;

                case ManifoldState::Beam:
                    matrix_str += '|';
                    break;

                default:
                    break;
            }
        }

        matrix_str += '\n';
    }

    return matrix_str;
}

std::string TachyonManifold::get_simulated_matrix_str() const {
    std::size_t rows = m_simulated_matrix.size();
    std::size_t cols = m_simulated_matrix[0].size();

    std::string matrix_str;
    matrix_str.reserve(rows * cols);

    for (std::size_t row = 0; row < rows; row++) {
        for (std::size_t col = 0; col < cols; col++) {
            ManifoldState state = m_simulated_matrix[row][col];
            switch (state) {
                case ManifoldState::Empty:
                    matrix_str += '.';
                    break;

                case ManifoldState::Splitter:
                    matrix_str += '^';
                    break;

                case ManifoldState::Beam:
                    matrix_str += '|';
                    break;

                default:
                    break;
            }
        }

        matrix_str += '\n';
    }

    return matrix_str;
}

int TachyonManifold::get_split_count() const { return m_split_count; }

void TachyonManifold::run_full_simulation() {
    for (std::size_t step = 0; step < m_simulated_matrix.size() - 1; step++) {
        std::cout << std::format("Running simulation step {}\n", step);

        advance_one_simulation_step(static_cast<int>(step));

        std::cout << "\n";
    }
}

long long TachyonManifold::run_full_quantum_simulation() {
    std::vector<ManifoldState> first_row = m_simulated_matrix[0];
    int beam_column                      = 0;

    for (std::size_t col = 0; col < first_row.size(); col++) {
        if (m_simulated_matrix[0][col] == ManifoldState::Beam) {
            beam_column = static_cast<int>(col);
        }
    }

    long long total_timelines_count = advance_quantum_beam(0, beam_column);

    return total_timelines_count;
}

/*
 * PRIVATE METHODS
 */

void TachyonManifold::advance_one_simulation_step(int step_number) {
    int total_states_count = static_cast<int>(m_simulated_matrix.size());

    if (step_number < 0 || step_number >= total_states_count) {
        throw std::runtime_error(
            std::format("Simulating an invalid step number, total steps count "
                        "= {}, step_number = {}",
                        total_states_count, step_number));
    }

    // Stop if we reach the end of the manifold
    if (step_number == total_states_count - 1) {
        return;
    }

    std::vector<ManifoldState> current_state =
        m_simulated_matrix[static_cast<std::size_t>(step_number)];
    std::vector<int> blocks_with_beams;
    for (std::size_t i = 0; i < current_state.size(); i++) {
        if (current_state[i] == ManifoldState::Beam) {
            blocks_with_beams.push_back(static_cast<int>(i));
        }
    }

    for (const int col : blocks_with_beams) {
        std::size_t col_idx = static_cast<std::size_t>(col);
        std::size_t row_idx = static_cast<std::size_t>(step_number + 1);

        if (m_simulated_matrix[row_idx][col_idx] == ManifoldState::Splitter) {
            split_beam(step_number + 1, col);
        } else if (m_simulated_matrix[row_idx][col_idx] ==
                   ManifoldState::Empty) {
            advance_beam(step_number + 1, col);
        }
    }
}

void TachyonManifold::split_beam(int row, int col) {
    std::size_t row_idx = static_cast<std::size_t>(row);
    std::size_t col_idx = static_cast<std::size_t>(col);
    if (m_simulated_matrix[row_idx][col_idx] != ManifoldState::Splitter) {
        throw std::runtime_error(std::format(
            "Cannot split beam at a non-splitter position at row={}, col={}",
            row, col));
    }

    if (col - 1 >= 0 &&
        m_simulated_matrix[row_idx][col_idx - 1] == ManifoldState::Empty) {
        m_simulated_matrix[row_idx][col_idx - 1] = ManifoldState::Beam;
    }

    if (col_idx + 1 < m_simulated_matrix.size() &&
        m_simulated_matrix[row_idx][col_idx + 1] == ManifoldState::Empty) {
        m_simulated_matrix[row_idx][col_idx + 1] = ManifoldState::Beam;
    }

    m_split_count++;

    std::cout << std::format("Splitted beam at splitter position [{}, {}]", row,
                             col)
              << "\n";
}

void TachyonManifold::advance_beam(int row, int col) {
    std::size_t row_idx = static_cast<std::size_t>(row);
    std::size_t col_idx = static_cast<std::size_t>(col);
    if (m_simulated_matrix[row_idx][col_idx] != ManifoldState::Empty &&
        m_simulated_matrix[row_idx][col_idx] != ManifoldState::Beam) {
        throw std::runtime_error(
            std::format("Cannot advance beam at a non-empty and non-beam "
                        "position at row={}, col={}",
                        row, col));
    }

    m_simulated_matrix[row_idx][col_idx] = ManifoldState::Beam;
    std::cout << std::format("Advanced beam at position [{}, {}]\n", row, col);
}

long long TachyonManifold::advance_quantum_beam(int row, int col) {
    std::string str_key        = get_string_from_coordinate(row, col);
    int total_simulation_steps = static_cast<int>(m_simulated_matrix.size());
    int total_columns          = static_cast<int>(m_simulated_matrix[0].size());

    if (row == total_simulation_steps) {
        std::cout << "End of manifold reached, completed one timeline\n";
        m_quantum_timelines_count_cache[str_key] = 1;
        return 1;
    }

    if (col < 0 || col > total_columns) {
        return 0;
    }

    if (m_quantum_timelines_count_cache.contains(str_key)) {
        std::cout << std::format(
            "Timelines count cache hit! Returning the cached value [{}, {}] = "
            "{}\n",
            row, col, m_quantum_timelines_count_cache[str_key]);
        return m_quantum_timelines_count_cache[str_key];
    }

    std::size_t row_idx             = static_cast<std::size_t>(row);
    std::size_t col_idx             = static_cast<std::size_t>(col);
    ManifoldState original_state    = m_simulated_matrix[row_idx][col_idx];
    long long total_timelines_count = 0;

    if (original_state == ManifoldState::Empty) {
        m_simulated_matrix[row_idx][col_idx] = ManifoldState::Beam;

        total_timelines_count = advance_quantum_beam(row + 1, col);
    } else if (original_state == ManifoldState::Beam) {
        total_timelines_count = advance_quantum_beam(row + 1, col);
    } else if (original_state == ManifoldState::Splitter) {
        long timelines_count_left  = advance_quantum_beam(row, col - 1);
        long timelines_count_right = advance_quantum_beam(row, col + 1);

        total_timelines_count = timelines_count_left + timelines_count_right;
    }

    m_simulated_matrix[row_idx][col_idx]     = original_state;
    m_quantum_timelines_count_cache[str_key] = total_timelines_count;

    return total_timelines_count;
}

std::string TachyonManifold::get_string_from_coordinate(int row,
                                                        int col) const {
    return std::format("{}___{}", row, col);
}