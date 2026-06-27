#pragma once
#include <optional>
#include <utility>

/// A single Processing Element in a weight-stationary systolic array.
/// Each PE holds one weight and performs one MAC per clock cycle.
class PE {
public:
    explicit PE(float weight);

    /// Execute one clock cycle.
    ///   act_in  — activation arriving from the left (nullopt = bubble/no-op)
    ///   psum_in — partial sum arriving from above
    /// Returns (act_out, psum_out):
    ///   act_out  — activation forwarded rightward (same value as act_in)
    ///   psum_out — updated partial sum forwarded downward
    std::pair<std::optional<float>, float> step(
        std::optional<float> act_in,
        float                psum_in) const;

    float getWeight() const;

private:
    float weight_;
};
