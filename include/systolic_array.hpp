#pragma once
#include <vector>
#include <optional>
#include <utility>
#include "pe.hpp"

/// A 2D weight-stationary systolic array of Processing Elements.
/// Weights are loaded once at construction; activations stream left-to-right
/// and partial sums accumulate top-to-bottom, forming a diagonal wavefront.
class SystolicArray {
public:
    /// Build the array from a weight matrix.
    /// weights[r][c] is pre-loaded into the PE at position (r, c).
    explicit SystolicArray(std::vector<std::vector<float>> weights);

    struct TickResult {
        std::vector<std::vector<std::optional<float>>> next_act_state;
        std::vector<std::vector<float>>                next_psum_state;
        std::vector<float>                             bottom_outputs;
    };

    /// Advance every PE by one clock cycle.
    ///   act_state   — activation at each PE from the previous cycle
    ///   psum_state  — partial sum at each PE from the previous cycle
    ///   left_inputs — activations entering each row from the left edge
    TickResult tick(
        const std::vector<std::vector<std::optional<float>>>& act_state,
        const std::vector<std::vector<float>>&                psum_state,
        const std::vector<std::optional<float>>&              left_inputs) const;

    float getWeight(size_t r, size_t c) const;
    std::pair<size_t, size_t> dimensions() const;

    size_t rows;
    size_t cols;

private:
    std::vector<std::vector<PE>> pes_;
};
