#include "faultq/ir.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace faultq {

Circuit::Circuit(uint32_t num_qubits) : num_qubits_(num_qubits) {
    if (num_qubits == 0) {
        throw std::invalid_argument("Circuit must have at least 1 qubit");
    }
}

void Circuit::check_qubit(uint32_t q) const {
    if (q >= num_qubits_) {
        throw std::out_of_range("Qubit index " + std::to_string(q) + " out of range [0, " +
                                std::to_string(num_qubits_) + ")");
    }
}

void Circuit::check_prob(double p) const {
    if (!(p >= 0.0 && p <= 1.0)) {
        throw std::invalid_argument("Error probability must be in [0.0, 1.0]");
    }
}

void Circuit::check_rec_offsets(const std::vector<int32_t>& rec_offsets) const {
    for (int32_t offset : rec_offsets) {
        if (offset >= 0) {
            throw std::invalid_argument("Measurement record offset must be negative (e.g., -1)");
        }
        const auto abs_offset = static_cast<uint32_t>(-offset);
        if (abs_offset > num_measurements_) {
            throw std::out_of_range("Measurement record offset rec[" + std::to_string(offset) +
                                    "] exceeds current measurement count " +
                                    std::to_string(num_measurements_));
        }
    }
}

Circuit& Circuit::x(uint32_t q) {
    check_qubit(q);
    ops_.push_back({OpType::X, {q}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::y(uint32_t q) {
    check_qubit(q);
    ops_.push_back({OpType::Y, {q}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::z(uint32_t q) {
    check_qubit(q);
    ops_.push_back({OpType::Z, {q}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::h(uint32_t q) {
    check_qubit(q);
    ops_.push_back({OpType::H, {q}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::s(uint32_t q) {
    check_qubit(q);
    ops_.push_back({OpType::S, {q}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::sdg(uint32_t q) {
    check_qubit(q);
    ops_.push_back({OpType::Sdg, {q}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::t(uint32_t q) {
    check_qubit(q);
    is_clifford_only_ = false;
    ops_.push_back({OpType::T, {q}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::rx(uint32_t q, double theta) {
    check_qubit(q);
    is_clifford_only_ = false;
    ops_.push_back({OpType::Rx, {q}, {theta}, {}, 0});
    return *this;
}

Circuit& Circuit::ry(uint32_t q, double theta) {
    check_qubit(q);
    is_clifford_only_ = false;
    ops_.push_back({OpType::Ry, {q}, {theta}, {}, 0});
    return *this;
}

Circuit& Circuit::rz(uint32_t q, double theta) {
    check_qubit(q);
    is_clifford_only_ = false;
    ops_.push_back({OpType::Rz, {q}, {theta}, {}, 0});
    return *this;
}

Circuit& Circuit::cx(uint32_t control, uint32_t target) {
    check_qubit(control);
    check_qubit(target);
    if (control == target) {
        throw std::invalid_argument("CX control and target qubits must be distinct");
    }
    ops_.push_back({OpType::CX, {control, target}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::cz(uint32_t q0, uint32_t q1) {
    check_qubit(q0);
    check_qubit(q1);
    if (q0 == q1) {
        throw std::invalid_argument("CZ qubits must be distinct");
    }
    ops_.push_back({OpType::CZ, {q0, q1}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::swap(uint32_t q0, uint32_t q1) {
    check_qubit(q0);
    check_qubit(q1);
    if (q0 == q1) {
        throw std::invalid_argument("SWAP qubits must be distinct");
    }
    ops_.push_back({OpType::SWAP, {q0, q1}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::ccx(uint32_t c0, uint32_t c1, uint32_t target) {
    check_qubit(c0);
    check_qubit(c1);
    check_qubit(target);
    if (c0 == c1 || c0 == target || c1 == target) {
        throw std::invalid_argument("CCX qubits must be pairwise distinct");
    }
    is_clifford_only_ = false;
    ops_.push_back({OpType::CCX, {c0, c1, target}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::measure(uint32_t q) {
    check_qubit(q);
    ops_.push_back({OpType::M, {q}, {}, {}, 0});
    ++num_measurements_;
    return *this;
}

Circuit& Circuit::measure_all() {
    for (uint32_t q = 0; q < num_qubits_; ++q) {
        measure(q);
    }
    return *this;
}

Circuit& Circuit::reset(uint32_t q) {
    check_qubit(q);
    ops_.push_back({OpType::R, {q}, {}, {}, 0});
    return *this;
}

Circuit& Circuit::mr(uint32_t q) {
    check_qubit(q);
    ops_.push_back({OpType::MR, {q}, {}, {}, 0});
    ++num_measurements_;
    return *this;
}

Circuit& Circuit::depolarize1(uint32_t q, double p) {
    check_qubit(q);
    check_prob(p);
    ops_.push_back({OpType::Depolarize1, {q}, {p}, {}, 0});
    return *this;
}

Circuit& Circuit::depolarize2(uint32_t q0, uint32_t q1, double p) {
    check_qubit(q0);
    check_qubit(q1);
    if (q0 == q1) {
        throw std::invalid_argument("DEPOLARIZE2 qubits must be distinct");
    }
    check_prob(p);
    ops_.push_back({OpType::Depolarize2, {q0, q1}, {p}, {}, 0});
    return *this;
}

Circuit& Circuit::x_error(uint32_t q, double p) {
    check_qubit(q);
    check_prob(p);
    ops_.push_back({OpType::XError, {q}, {p}, {}, 0});
    return *this;
}

Circuit& Circuit::z_error(uint32_t q, double p) {
    check_qubit(q);
    check_prob(p);
    ops_.push_back({OpType::ZError, {q}, {p}, {}, 0});
    return *this;
}

Circuit& Circuit::erasure(uint32_t q, double p) {
    check_qubit(q);
    check_prob(p);
    ops_.push_back({OpType::Erasure, {q}, {p}, {}, 0});
    return *this;
}

Circuit& Circuit::detector(std::vector<int32_t> rec_offsets, std::vector<double> coords) {
    check_rec_offsets(rec_offsets);
    ops_.push_back({OpType::Detector, {}, std::move(coords), std::move(rec_offsets), 0});
    ++num_detectors_;
    return *this;
}

Circuit& Circuit::observable_include(uint32_t observable_id, std::vector<int32_t> rec_offsets) {
    check_rec_offsets(rec_offsets);
    ops_.push_back({OpType::ObservableInclude, {}, {}, std::move(rec_offsets), observable_id});
    return *this;
}

Circuit& Circuit::tick() {
    ops_.push_back({OpType::Tick, {}, {}, {}, 0});
    return *this;
}

std::string Circuit::to_stim() const {
    if (!is_clifford_only_) {
        throw std::runtime_error("Cannot export non-Clifford circuit to Stim format");
    }
    std::ostringstream out;
    out << std::setprecision(10);

    for (const Operation& op : ops_) {
        switch (op.type) {
            case OpType::X:
                out << "X " << op.targets[0] << '\n';
                break;
            case OpType::Y:
                out << "Y " << op.targets[0] << '\n';
                break;
            case OpType::Z:
                out << "Z " << op.targets[0] << '\n';
                break;
            case OpType::H:
                out << "H " << op.targets[0] << '\n';
                break;
            case OpType::S:
                out << "S " << op.targets[0] << '\n';
                break;
            case OpType::Sdg:
                out << "S_DAG " << op.targets[0] << '\n';
                break;
            case OpType::CX:
                out << "CX " << op.targets[0] << ' ' << op.targets[1] << '\n';
                break;
            case OpType::CZ:
                out << "CZ " << op.targets[0] << ' ' << op.targets[1] << '\n';
                break;
            case OpType::SWAP:
                out << "SWAP " << op.targets[0] << ' ' << op.targets[1] << '\n';
                break;
            case OpType::M:
                out << "M " << op.targets[0] << '\n';
                break;
            case OpType::R:
                out << "R " << op.targets[0] << '\n';
                break;
            case OpType::MR:
                out << "MR " << op.targets[0] << '\n';
                break;
            case OpType::Depolarize1:
                out << "DEPOLARIZE1(" << op.params[0] << ") " << op.targets[0] << '\n';
                break;
            case OpType::Depolarize2:
                out << "DEPOLARIZE2(" << op.params[0] << ") " << op.targets[0] << ' '
                    << op.targets[1] << '\n';
                break;
            case OpType::XError:
                out << "X_ERROR(" << op.params[0] << ") " << op.targets[0] << '\n';
                break;
            case OpType::ZError:
                out << "Z_ERROR(" << op.params[0] << ") " << op.targets[0] << '\n';
                break;
            case OpType::Erasure:
                // Stim models heralded erasure at circuit level via HERALDED_ERASE(p) or
                // depolarize approximation; we emit HERALDED_ERASE(p) (Stim >= 1.14).
                out << "HERALDED_ERASE(" << op.params[0] << ") " << op.targets[0] << '\n';
                break;
            case OpType::Detector:
                out << "DETECTOR";
                if (!op.params.empty()) {
                    out << '(';
                    for (size_t i = 0; i < op.params.size(); ++i) {
                        if (i > 0) {
                            out << ", ";
                        }
                        out << op.params[i];
                    }
                    out << ')';
                }
                for (int32_t offset : op.rec_offsets) {
                    out << " rec[" << offset << ']';
                }
                out << '\n';
                break;
            case OpType::ObservableInclude:
                out << "OBSERVABLE_INCLUDE(" << op.observable_id << ')';
                for (int32_t offset : op.rec_offsets) {
                    out << " rec[" << offset << ']';
                }
                out << '\n';
                break;
            case OpType::Tick:
                out << "TICK\n";
                break;
            case OpType::T:
            case OpType::Rx:
            case OpType::Ry:
            case OpType::Rz:
            case OpType::CCX:
                throw std::runtime_error("Non-Clifford gate encountered during Stim export");
        }
    }
    return out.str();
}

}  // namespace faultq
