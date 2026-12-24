# ADR-003: SIMD Pauli-Frame Bit-Slicing and Zero-Allocation Union-Find Arena

- **Status:** Accepted
- **Date:** 2026-12-24
- **Author:** Pedro Luís

## Context

To support real-time interactive benchmarking (`FaultQ Studio`) and trustworthy tail-latency ($p_{99}, p_{99.9}$) measurement for sliding-window decoding, two hot loops dominate execution cost:

1. **Noisy QEC Sampling:** Running an $O(n^2)$ Aaronson-Gottesman tableau per shot is orders of magnitude too slow for interactive threshold sweeps.
2. **Syndrome Decoding:** Heap allocations (`std::vector` resizing, `std::unordered_map`) inside `decode_shot()` introduce allocator jitter that corrupts $p_{99}$ latency profiles.

## Decision

1. **Pauli-Frame Bit-Slicing (SoA):** Compute the noiseless reference sample once via the CHP tableau, then propagate error frames in batches of **256 shots** (`alignas(64)` arrays of `4 x uint64_t` per qubit for X and Z components), enabling auto-vectorized AVX2 / NEON / WASM-SIMD128 `XOR` operations.
2. **Union-Find Zero-Allocation Arena:** Pre-allocate flat `std::vector<uint32_t>` buffers per decoder instance (`parent`, `rank_sz`, `parity`, `touched_gen`, `active_boundary`). Reset between shots in **$O(1)$** by incrementing a `current_gen` counter (Generation-ID lazy reset) rather than calling `std::fill` over the full graph.
3. **CI Enforcement:** Add a dedicated unit test verifying **zero calls to global `operator new`** during `UnionFindDecoder::decode_shot()`.

## Consequences

- 100×–1000× speedup over per-shot tableau sampling, enabling live progressive Monte Carlo streaming.
- Predictable sub-microsecond to microsecond $p_{99}$ latency profiles suitable for superconducting (1 µs) cycle-budget analysis.
