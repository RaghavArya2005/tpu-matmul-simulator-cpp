#include "scheduler.hpp"
#include "visualizer.hpp"
#include <cassert>
#include <cstddef>

std::vector<std::vector<float>> systolicMatmul(
    const SystolicArray&                   array,
    const std::vector<std::vector<float>>& A,
    int                                    speed_ms)
{
    const size_t M = A.size();
    const size_t K = A[0].size();   // inner dimension; must equal array.rows
    const size_t N = array.cols;    // output columns

    assert(array.rows == K && "Inner dimension of A must match number of array rows (= rows of B)");

    std::vector<std::vector<float>> C(M, std::vector<float>(N, 0.0f));

    // From the original article:  total_cycles = K + rows + cols - 2
    // In this variant rows = K, cols = N, so: 2K + N - 2.
    // This is large enough that column c's result arrives at cycle K-1+c,
    // and K-1+(N-1) = K+N-2 < 2K+N-2 for all K >= 1.
    const int total_cycles = static_cast<int>(2 * K + N - 2);

    for (size_t i = 0; i < M; ++i) {
        // Reset per-row pipeline state.
        auto act_state  = std::vector<std::vector<std::optional<float>>>(
                              K, std::vector<std::optional<float>>(N, std::nullopt));
        auto psum_state = std::vector<std::vector<float>>(K, std::vector<float>(N, 0.0f));

        for (int t = 0; t < total_cycles; ++t) {
            // Staggered feeding: array row r receives A[i][r] at cycle t == r.
            // All other rows receive a bubble (nullopt) this cycle.
            std::vector<std::optional<float>> left_inputs(K, std::nullopt);
            if (t < static_cast<int>(K))
                left_inputs[static_cast<size_t>(t)] = A[i][static_cast<size_t>(t)];

            auto result    = array.tick(act_state, psum_state, left_inputs);
            act_state      = result.next_act_state;
            psum_state     = result.next_psum_state;

            // Column c's result is ready at exactly cycle K-1+c.
            for (size_t c = 0; c < N; ++c)
                if (t == static_cast<int>(K - 1 + c))
                    C[i][c] = result.bottom_outputs[c];

            if (speed_ms > 0)
                visualize(array, act_state, psum_state, left_inputs,
                          result.bottom_outputs, t, total_cycles, i, M, speed_ms);
        }
    }
    return C;
}

std::vector<std::vector<float>> naiveMatmul(
    const std::vector<std::vector<float>>& A,
    const std::vector<std::vector<float>>& B)
{
    const size_t M = A.size(), K = B.size(), N = B[0].size();
    std::vector<std::vector<float>> C(M, std::vector<float>(N, 0.0f));
    for (size_t i = 0; i < M; ++i)
        for (size_t j = 0; j < N; ++j)
            for (size_t k = 0; k < K; ++k)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}
