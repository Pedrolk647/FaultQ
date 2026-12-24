# FaultQ

[![CI](https://github.com/Pedrolk647/FaultQ/actions/workflows/ci.yml/badge.svg)](https://github.com/Pedrolk647/FaultQ/actions/workflows/ci.yml)
[![License](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](LICENSE)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C.svg)](CMakeLists.txt)
[![Python](https://img.shields.io/badge/Python-3.11%20|%203.12%20|%203.13-3776AB.svg)](pyproject.toml)

**FaultQ** is an interactive, high-performance benchmarking platform for **Fault-Tolerant Quantum Computing (FTQC)** and **Quantum Error Correction (QEC)** circuits, built on a **C++20 SIMD / zero-allocation core** with **Python (`nanobind`)** orchestration and an interactive **WebGL/WebAssembly** studio.

## Why FaultQ?

Existing QEC libraries excel in narrow silos: fast CLI simulators (`Stim`, `Sinter`, `PyMatching`) lack real-time tail-latency/backlog profiling and interactive failure inspection, while visual circuit editors (`Crumble`, `Quirk`) do not run statistical threshold benchmarks or compare decoders. **FaultQ bridges that gap:**

- **Real-Time Tail Latency & Sliding-Window Backlog:** Measures $p_{50}, p_{95}, p_{99}, p_{99.9}$ latency directly inside C++ and checks Terhal's backlog condition against physical cycle budgets (1 µs superconducting, 100 µs trapped-ion, 1 ms neutral-atom).
- **High-Throughput Core (`faultq-core`):** Stride-based StateVector (OpenMP), 64-bit packed Aaronson-Gottesman Tableau, and **256-shot SIMD Pauli-Frame Sampler** with geometric rare-error skipping.
- **Zero-Allocation Union-Find (`faultq-qec`):** Arena-backed C++20 Union-Find decoder (unweighted, log-likelihood weighted, and **erasure-aware**) with $O(1)$ Generation-ID reset, exposed as a `sinter.Decoder` plugin alongside `PyMatching v2`.
- **Realistic Hardware Noise:** Circuit-level depolarizing, **Z-biased noise ($\eta = p_Z/p_X$)** with **XZZX Surface Code**, **erasure conversion**, and heterogeneous **qubit dropout** profiles.
- **NISQ-to-FTQC Bridge (`faultq-bench`):** Standard & Interleaved Randomized Benchmarking feeding directly into QEC noise models to project suppression factor $\Lambda$ and megaquop/teraquop physical qubit footprints on a **Pareto frontier**.
- **Interactive Failure Autopsy (`faultq-studio`):** Progressive live Monte Carlo streaming + 3D spacetime DEM failure inspector (real error vs. decoder correction).

Every simulation kernel and QEC code generator is **continuously cross-validated in CI** against **Qiskit Aer**, **Stim**, and **PyMatching v2**.

## Repository Layout

```text
FaultQ/
├── CMakeLists.txt          # C++20 build (libfaultq, nanobind extension, GoogleTest, Google Benchmark)
├── CMakePresets.json       # Presets: debug, release-simd, asan-ubsan
├── pyproject.toml          # scikit-build-core, ruff, mypy --strict, pytest
├── docs/adr/               # Architecture Decision Records (endianness, PRNG, SIMD/Arena)
├── cpp/
│   ├── include/faultq/     # Public C++20 headers (ir.hpp, prng.hpp, ...)
│   ├── src/                # C++20 sources + nanobind Python module
│   ├── tests/              # GoogleTest unit tests
│   └── benchmarks/         # Google Benchmark throughput & tail-latency suites
├── python/faultq/          # Python packages (codes, noise, decoders, bench, server)
├── studio/                 # Interactive frontend (React + TypeScript + Three.js)
└── tests/                  # pytest + Hypothesis + Aer/Stim/PyMatching cross-validation
```

## Quickstart (Development)

```bash
# 1. Editable Python + C++20 build via uv / scikit-build-core
uv venv
uv pip install -e ".[dev]"

# 2. Run Python & C++ tests
pytest
cmake --preset debug && cmake --build --preset debug && ctest --preset debug --output-on-failure
```

## Roadmap (12-Week Release Plan)

- **M1 (`faultq-core v0.1`):** Circuit IR, StateVector (OpenMP), CHP Tableau, SIMD Pauli-Frame Sampler — validated vs. Qiskit Aer & Stim.
- **M2 (`faultq-qec v0.1`):** Rotated Surface & XZZX codes, Biased/Erasure/Dropout noise, Zero-Alloc Union-Find & Sliding-Window engine.
- **M3 (`faultq-bench v0.1`):** 1q/2q & Interleaved RB, RB→DEM bridge, $p_{99}$/backlog profiler, Pareto frontier & automated PDF/MD reports.
- **M4 (`FaultQ v1.0`):** Interactive `FaultQ Studio` (Live Monte Carlo + 3D Failure Autopsy), GitHub Pages WASM demo, technical preprint & Zenodo DOI.

## License

Licensed under the [Apache License 2.0](LICENSE).
