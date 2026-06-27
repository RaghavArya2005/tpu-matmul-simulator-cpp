#include "systolic_array.hpp"

SystolicArray::SystolicArray(std::vector<std::vector<float>> weights)
    : rows(weights.size())
    , cols(weights.empty() ? 0 : weights[0].size())
{
    pes_.reserve(rows);
    for (auto& row : weights) {
        std::vector<PE> pe_row;
        pe_row.reserve(row.size());
        for (float w : row) pe_row.emplace_back(w);
        pes_.push_back(std::move(pe_row));
    }
}

SystolicArray::TickResult SystolicArray::tick(
    const std::vector<std::vector<std::optional<float>>>& act_state,
    const std::vector<std::vector<float>>&                psum_state,
    const std::vector<std::optional<float>>&              left_inputs) const
{
    TickResult res;
    res.next_act_state .assign(rows, std::vector<std::optional<float>>(cols, std::nullopt));
    res.next_psum_state.assign(rows, std::vector<float>(cols, 0.0f));
    res.bottom_outputs .assign(cols, 0.0f);

    for (size_t r = 0; r < rows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            // Leftmost column gets a fresh input; others get the activation
            // that was sitting one column to the left last cycle.
            auto act_in = (c == 0) ? left_inputs[r] : act_state[r][c - 1];

            // Top row always receives psum = 0; lower rows pull from the PE above.
            float psum_in = (r == 0) ? 0.0f : psum_state[r - 1][c];

            auto [act_out, psum_out] = pes_[r][c].step(act_in, psum_in);

            res.next_act_state [r][c] = act_out;
            res.next_psum_state[r][c] = psum_out;
            if (r == rows - 1) res.bottom_outputs[c] = psum_out;
        }
    }
    return res;
}

float SystolicArray::getWeight(size_t r, size_t c) const {
    return pes_[r][c].getWeight();
}

std::pair<size_t, size_t> SystolicArray::dimensions() const {
    return {rows, cols};
}
