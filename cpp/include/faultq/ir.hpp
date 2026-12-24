#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace faultq {

enum class OpType : uint8_t {
    // 1-qubit Clifford & non-Clifford gates
    X,
    Y,
    Z,
    H,
    S,
    Sdg,
    T,
    Rx,
    Ry,
    Rz,
    // Multi-qubit gates
    CX,
    CZ,
    SWAP,
    CCX,
    // Measurement & reset
    M,
    R,
    MR,
    // Noise channels
    Depolarize1,
    Depolarize2,
    XError,
    ZError,
    Erasure,
    // QEC annotations & timing
    Detector,
    ObservableInclude,
    Tick,
};

struct Operation {
    OpType type;
    std::vector<uint32_t> targets;
    std::vector<double> params;       // angle (rad), error probability, or detector coords (x,y,t)
    std::vector<int32_t> rec_offsets; // negative Stim-style measurement record offsets: rec[-k]
    uint32_t observable_id = 0;       // used only for ObservableInclude
};

/// Intermediate Representation (IR) shared across StateVector, CHP Tableau,
/// SIMD Pauli-Frame Sampler, and Stim DEM export.
class Circuit {
  public:
    explicit Circuit(uint32_t num_qubits);

    [[nodiscard]] uint32_t num_qubits() const noexcept { return num_qubits_; }
    [[nodiscard]] uint32_t num_measurements() const noexcept { return num_measurements_; }
    [[nodiscard]] uint32_t num_detectors() const noexcept { return num_detectors_; }
    [[nodiscard]] const std::vector<Operation>& ops() const noexcept { return ops_; }
    [[nodiscard]] bool is_clifford_only() const noexcept { return is_clifford_only_; }

    // 1-qubit gates
    Circuit& x(uint32_t q);
    Circuit& y(uint32_t q);
    Circuit& z(uint32_t q);
    Circuit& h(uint32_t q);
    Circuit& s(uint32_t q);
    Circuit& sdg(uint32_t q);
    Circuit& t(uint32_t q);
    Circuit& rx(uint32_t q, double theta);
    Circuit& ry(uint32_t q, double theta);
    Circuit& rz(uint32_t q, double theta);

    // Multi-qubit gates
    Circuit& cx(uint32_t control, uint32_t target);
    Circuit& cz(uint32_t q0, uint32_t q1);
    Circuit& swap(uint32_t q0, uint32_t q1);
    Circuit& ccx(uint32_t c0, uint32_t c1, uint32_t target);

    // Measurements & resets
    Circuit& measure(uint32_t q);
    Circuit& measure_all();
    Circuit& reset(uint32_t q);
    Circuit& mr(uint32_t q);

    // Noise channels
    Circuit& depolarize1(uint32_t q, double p);
    Circuit& depolarize2(uint32_t q0, uint32_t q1, double p);
    Circuit& x_error(uint32_t q, double p);
    Circuit& z_error(uint32_t q, double p);
    Circuit& erasure(uint32_t q, double p);

    // QEC annotations
    Circuit& detector(std::vector<int32_t> rec_offsets, std::vector<double> coords = {});
    Circuit& observable_include(uint32_t observable_id, std::vector<int32_t> rec_offsets);
    Circuit& tick();

    /// Export Clifford/QEC circuit to Stim text syntax for cross-validation & DEM extraction.
    /// Throws std::runtime_error if the circuit contains non-Clifford operations.
    [[nodiscard]] std::string to_stim() const;

  private:
    void check_qubit(uint32_t q) const;
    void check_prob(double p) const;
    void check_rec_offsets(const std::vector<int32_t>& rec_offsets) const;

    uint32_t num_qubits_;
    uint32_t num_measurements_ = 0;
    uint32_t num_detectors_ = 0;
    bool is_clifford_only_ = true;
    std::vector<Operation> ops_;
};

}  // namespace faultq
