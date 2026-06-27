#include "pe.hpp"

PE::PE(float weight) : weight_(weight) {}

std::pair<std::optional<float>, float> PE::step(
    std::optional<float> act_in,
    float                psum_in) const
{
    if (act_in.has_value()) {
        float psum_out = psum_in + act_in.value() * weight_;
        return {act_in, psum_out};     // pass activation rightward, updated psum downward
    }
    return {std::nullopt, psum_in};    // bubble: just forward the partial sum unchanged
}

float PE::getWeight() const { return weight_; }
