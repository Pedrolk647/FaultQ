# ADR-001: Little-Endian Qubit Ordering Convention

- **Status:** Accepted
- **Date:** 2026-12-24
- **Author:** Pedro Luís

## Context

When cross-validating `faultq-core`'s StateVector simulator against **Qiskit Aer**, mismatching the bit ordering of basis states causes silent amplitude permutation failures. Qiskit uses **little-endian** ordering, where qubit `0` corresponds to the least significant bit (`1ULL << 0`) of the basis state index `i`.

## Decision

1. In `faultq::StateVectorSim`, **qubit `k` maps to bit `k` (`1ULL << k`)** of the amplitude index `i` (little-endian), matching Qiskit Aer directly.
2. In bitstring outputs and Stim-compatible measurement records, measurement index `m` corresponds to chronological order of measurement operations (`rec[-1]` is the most recent measurement).
3. All cross-validation tests against Qiskit Aer compare full complex statevectors up to global phase (or exact amplitudes when global phase matches) with tolerance `< 1e-10`.

## Consequences

- Zero index-reversal overhead when comparing against `qiskit.quantum_info.Statevector`.
- Stride-based 1-qubit gate kernels iterate cleanly over pairs `(i, i | (1ULL << k))` with stride `1ULL << k`.
