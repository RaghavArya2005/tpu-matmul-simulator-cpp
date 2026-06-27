#pragma once
#include <vector>
#include <optional>
#include "systolic_array.hpp"

/// Render the array state to the terminal for one cycle.
/// Clears the screen, prints the grid, then sleeps for speed_ms milliseconds.
///
/// Parameters mirror the state AFTER the tick so the display reflects the
/// result of the current cycle (activations already moved, psums updated).
///   left_inputs    — what entered from the left THIS cycle
///   bottom_outputs — partial sums that exited the bottom THIS cycle
void visualize(
    const SystolicArray&                                  array,
    const std::vector<std::vector<std::optional<float>>>& act_state,
    const std::vector<std::vector<float>>&                psum_state,
    const std::vector<std::optional<float>>&              left_inputs,
    const std::vector<float>&                             bottom_outputs,
    int                                                   cycle,
    int                                                   total_cycles,
    size_t                                                output_row,
    size_t                                                total_output_rows,
    int                                                   speed_ms);
