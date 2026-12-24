"""Unit and property-based tests for FaultQ Circuit IR and deterministic PRNG."""

from __future__ import annotations

import pytest
from hypothesis import given
from hypothesis import strategies as st

import faultq as fq


def test_repetition_snippet_stim_export() -> None:
    c = fq.Circuit(3)
    c.reset(0).reset(1).reset(2)
    c.cx(0, 1).cx(2, 1).depolarize2(2, 1, 0.005)
    c.mr(1).detector([-1], [1.0, 0.0, 0.0])
    c.measure(0).observable_include(0, [-1])

    assert c.num_qubits == 3
    assert c.num_measurements == 2
    assert c.num_detectors == 1
    assert c.is_clifford_only

    stim_str = c.to_stim()
    assert "CX 0 1" in stim_str
    assert "DETECTOR(1, 0, 0) rec[-1]" in stim_str
    assert "OBSERVABLE_INCLUDE(0) rec[-1]" in stim_str

    # Optional cross-check with Stim parser when installed
    stim = pytest.importorskip("stim")
    parsed = stim.Circuit(stim_str)
    assert parsed.num_detectors == 1
    assert parsed.num_observables == 1


def test_non_clifford_blocks_stim_export() -> None:
    c = fq.Circuit(2)
    c.h(0).t(0).cx(0, 1)
    assert not c.is_clifford_only
    with pytest.raises(RuntimeError):
        c.to_stim()


@given(seed=st.integers(min_value=0, max_value=2**63 - 1))
def test_prng_determinism_property(seed: int) -> None:
    r1 = fq.Prng(seed)
    r2 = fq.Prng(seed)
    seq1 = [r1.next_u64() for _ in range(16)]
    seq2 = [r2.next_u64() for _ in range(16)]
    assert seq1 == seq2
    for _ in range(16):
        u = r1.next_uniform()
        assert 0.0 <= u < 1.0
