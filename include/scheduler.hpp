#pragma once
#include <vector>
#include "systolic_array.hpp"

/// Compute C = A x B through the systolic array.
///
/// A must be M x K. The array must be K x N (B pre-loaded as weights).
/// Returns C of size M x N.
///
/// Scheduling strategy (from the article):
///   For each output row i of C, feed A[i][r] into array row r at cycle r
///   (staggered by one cycle). Column c's result appears at cycle K-1+c.
///   Total cycles per output row = 2K + N - 2.
///
/// speed_ms: delay per cycle in ms for live visualization (0 = no vis).
std::vector<std::vector<float>> systolicMatmul(
    const SystolicArray&                   array,
    const std::vector<std::vector<float>>& A,
    int                                    speed_ms = 0);

/// Naive triple-loop matmul for correctness verification.
std::vector<std::vector<float>> naiveMatmul(
    const std::vector<std::vector<float>>& A,
    const std::vector<std::vector<float>>& B);
