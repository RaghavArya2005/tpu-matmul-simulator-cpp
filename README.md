# TPU Matmul Simulator (C++)

A C++17 port of [Owumi Festus's Rust TPU systolic array simulator](https://medium.com/@owumifestus/under-the-hood-of-matmuls-a-rust-simulation-of-the-tpus-systolic-array-85de46afec4b).

Models the **weight-stationary dataflow** of the matrix multiply unit (MXU) inside a TPU: weights sit still in a 2D grid of Processing Elements, activations stream left-to-right, and partial sums accumulate top-to-bottom forming a diagonal wavefront.

> **Scope note:** Like the original, this models only the core dataflow — no tiling, memory hierarchy, or instruction scheduling.

## Requirements

- CMake ≥ 3.14
- A C++17-capable compiler (GCC 8+, Clang 7+, MSVC 2017+)

## Quick start

```bash
git clone https://github.com/YOUR_USERNAME/tpu-matmul-simulator-cpp
cd tpu-matmul-simulator-cpp
make demo                   # 2x2 matmul at 300 ms/cycle
make run-2x2 SPEED=100      # faster
make run-2x2 SPEED=0        # no visualization, instant
make run-2x2 SPEED=2000     # slow — study each cycle
```

Or with CMake directly:

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4
./matmul_2x2 --speed 500
```

## Project layout

```
include/
  pe.hpp              — PE class (one MAC unit)
  systolic_array.hpp  — 2D array of PEs + tick()
  scheduler.hpp       — staggered feeding + result collection
  visualizer.hpp      — terminal cycle animation
src/
  pe.cpp
  systolic_array.cpp
  scheduler.cpp
  visualizer.cpp
examples/
  matmul_2x2.cpp      — 2x2 demo with CLI speed flag
```

## What the visualizer shows

```
  [act_in] --> | W: weight  | --> [act_out]
               | A: act     |
               | P: psum    |
                     |
                     v
                 [psum_out]   (result when at bottom row)
```

- **W** — weight stored in the PE (never moves)
- **A** — activation currently at this PE
- **P** — partial sum accumulated so far
- Left column — activation entering from outside this cycle
- Bottom row — final dot-product results

## Scheduling

For `C = A × B` where A is M×K and B is K×N:

1. B is pre-loaded as weights into a K-row × N-column array.
2. For each output row `i`, A[i][r] is fed into array row `r` at cycle `r` (staggered).
3. Column `c`'s result appears at cycle `K − 1 + c`.
4. Total cycles per output row: `2K + N − 2`.

## References

- [Original Rust article](https://medium.com/@owumifestus/under-the-hood-of-matmuls-a-rust-simulation-of-the-tpus-systolic-array-85de46afec4b) — Owumi Festus
- [Original Rust repo](https://github.com/Ayobami-00/tpu-matmul-simulator-rs) — Ayobami-00
- [Chewing on Chips substack](https://chewingonchips.substack.com/) — the series that inspired both
- [Google TPU architecture overview](https://docs.cloud.google.com/tpu/docs/system-architecture-tpu-vm)
