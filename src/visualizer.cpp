#include "visualizer.hpp"
#include <cstdio>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <thread>
#include <chrono>

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

static std::string fmtOpt(std::optional<float> v) {
    if (!v.has_value()) return "  -  ";
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << std::setw(5) << v.value();
    return oss.str();
}

static std::string fmtF(float v) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << std::setw(5) << v;
    return oss.str();
}

// ---------------------------------------------------------------------------
// Main visualizer
// ---------------------------------------------------------------------------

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
    int                                                   speed_ms)
{
    // Clear terminal and move cursor to top-left.
    std::cout << "\033[2J\033[H";

    const size_t rows = array.rows;
    const size_t cols = array.cols;

    // Each PE block is 11 chars wide: "+---------+"
    // Between blocks there is one space.
    // Left pad: "[ XX.X] --> " = 12 chars
    // Right pad: " --> [ XX.X]" = 12 chars (approximately)
    const int PE_W     = 11;     // "+---------+"
    const int LEFT_PAD = 14;     // "[  XX.X] --> "
    const int SEP      = 1;
    int grid_w = static_cast<int>(cols) * (PE_W + SEP) - SEP;  // PE boxes
    int total_w = LEFT_PAD + grid_w + 14;                        // with left/right flanks
    if (total_w < 60) total_w = 60;

    std::string thin(static_cast<size_t>(total_w), '-');
    std::string thick(static_cast<size_t>(total_w), '=');

    // ---- Header ----
    printf("+%s+\n", thin.c_str());
    printf("|  SYSTOLIC ARRAY SIMULATOR   "
           "  Computing row %zu / %zu   Cycle: %3d / %d",
           output_row + 1, total_output_rows, cycle + 1, total_cycles);
    int used = 52 + static_cast<int>(
        std::to_string(output_row + 1).size() +
        std::to_string(total_output_rows).size() +
        std::to_string(cycle + 1).size() +
        std::to_string(total_cycles).size());
    int pad = total_w - used;
    if (pad < 1) pad = 1;
    printf("%*s|\n", pad, "");
    printf("+%s+\n", thick.c_str());

    // ---- PSUM IN header (top row always receives 0) ----
    printf("|%*s", LEFT_PAD + 1, "PSUM IN (0 for top row)");
    // Center the psum-in values over each column
    printf("\n");
    printf("|%*s", LEFT_PAD, "");
    for (size_t c = 0; c < cols; ++c) {
        if (c > 0) printf(" ");
        printf("[%s]", fmtF(0.0f).c_str());
    }
    printf("%*s|\n", 13, "");

    // Downward arrows from psum-in
    printf("|%*s", LEFT_PAD, "");
    for (size_t c = 0; c < cols; ++c) {
        if (c > 0) printf(" ");
        printf("  |  ");
    }
    printf("%*s|\n", 13, "");
    printf("|%*s", LEFT_PAD, "");
    for (size_t c = 0; c < cols; ++c) {
        if (c > 0) printf(" ");
        printf("  v  ");
    }
    printf("%*s|\n", 13, "");
    printf("|\n");

    // ---- PE grid ----
    for (size_t r = 0; r < rows; ++r) {
        // Top border of PE boxes
        printf("|%*s", LEFT_PAD, "");
        for (size_t c = 0; c < cols; ++c) {
            if (c > 0) printf(" ");
            printf("+---------+");
        }
        printf("%*s|\n", 13, "");

        // Weight row
        printf("|%*s", LEFT_PAD, "");
        for (size_t c = 0; c < cols; ++c) {
            if (c > 0) printf(" ");
            printf("| W:%s |", fmtF(array.getWeight(r, c)).c_str());
        }
        printf("%*s|\n", 13, "");

        // Activation row — also shows left/right flank
        printf("|  [%s] --> ", fmtOpt(left_inputs[r]).c_str());
        for (size_t c = 0; c < cols; ++c) {
            if (c > 0) printf(" ");
            printf("| A:%s |", fmtOpt(act_state[r][c]).c_str());
        }
        // Right-exit: what is sitting at the rightmost PE (exits next cycle)
        std::optional<float> right_exit = act_state[r][cols - 1];
        printf(" --> [%s]  |\n", fmtOpt(right_exit).c_str());

        // Partial sum row
        printf("|%*s", LEFT_PAD, "");
        for (size_t c = 0; c < cols; ++c) {
            if (c > 0) printf(" ");
            printf("| P:%s |", fmtF(psum_state[r][c]).c_str());
        }
        printf("%*s|\n", 13, "");

        // Bottom border of PE boxes
        printf("|%*s", LEFT_PAD, "");
        for (size_t c = 0; c < cols; ++c) {
            if (c > 0) printf(" ");
            printf("+---------+");
        }
        printf("%*s|\n", 13, "");

        // Downward arrows between rows (or before PSUM OUT)
        printf("|%*s", LEFT_PAD, "");
        for (size_t c = 0; c < cols; ++c) {
            if (c > 0) printf(" ");
            printf("    |    ");
        }
        printf("%*s|\n", 14, "");
        printf("|%*s", LEFT_PAD, "");
        for (size_t c = 0; c < cols; ++c) {
            if (c > 0) printf(" ");
            printf("    v    ");
        }
        printf("%*s|\n", 14, "");
    }

    // ---- PSUM OUT ----
    printf("|%*s", LEFT_PAD, "");
    for (size_t c = 0; c < cols; ++c) {
        if (c > 0) printf(" ");
        printf("[%s]", fmtF(bottom_outputs[c]).c_str());
    }
    printf("%*s|\n", 13, "");
    printf("|%*sPSUM OUT (result)%*s|\n",
           LEFT_PAD, "", total_w - LEFT_PAD - 17, "");

    printf("|\n");
    printf("+%s+\n", thick.c_str());
    printf("|  W = weight   A = activation   P = partial sum");
    printf("%*s|\n", total_w - 47, "");
    printf("+%s+\n", thin.c_str());

    std::cout << std::flush;

    if (speed_ms > 0)
        std::this_thread::sleep_for(std::chrono::milliseconds(speed_ms));
}
