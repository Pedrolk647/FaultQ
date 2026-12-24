# ADR-002: Portable Deterministic PRNG (`xoshiro256++`)

- **Status:** Accepted
- **Date:** 2026-12-24
- **Author:** Pedro Luís

## Context

C++ standard library distributions such as `std::uniform_real_distribution` and `std::geometric_distribution` have **implementation-defined** algorithms across `libstdc++` (GCC), `libc++` (Clang), and Microsoft STL (MSVC). Relying on them breaks bit-for-bit reproducibility of Monte Carlo threshold curves and Randomized Benchmarking sequences across platforms.

## Decision

1. All random sampling in `libfaultq` MUST use `faultq::Prng` (`cpp/include/faultq/prng.hpp`), implementing **`xoshiro256++`** seeded via **`splitmix64`**.
2. Uniform floats in `[0, 1)` are computed directly as `(next_u64() >> 11) * 2^-53`.
3. Rare-error sampling for Pauli-Frame simulation uses explicit inverse-CDF geometric skipping (`floor(log(u) / log(1 - p))`) driven by `faultq::Prng`.
4. Python orchestration code MUST use explicit `np.random.default_rng(seed)` instances and never mutate the global `np.random.seed`.

## Consequences

- Identical seeds produce identical bitstreams on Linux, macOS, Windows, and WebAssembly.
- Zero external RNG dependencies and minimal register footprint in SIMD inner loops.
