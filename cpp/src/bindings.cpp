#include <nanobind/nanobind.h>
#include <nanobind/stl/string.h>
#include <nanobind/stl/vector.h>

#include "faultq/ir.hpp"
#include "faultq/prng.hpp"

namespace nb = nanobind;
using namespace nb::literals;

NB_MODULE(_core, m) {
    m.doc() = "FaultQ C++20 high-performance simulation and QEC decoding core.";

    nb::class_<faultq::Prng>(m, "Prng")
        .def(nb::init<uint64_t>(), "seed"_a = 0x5EED123456789ABCULL)
        .def("next_u64", &faultq::Prng::next_u64)
        .def("next_uniform", &faultq::Prng::next_uniform)
        .def("geometric_skip", &faultq::Prng::geometric_skip, "inv_log1mp"_a);

    nb::enum_<faultq::OpType>(m, "OpType")
        .value("X", faultq::OpType::X)
        .value("Y", faultq::OpType::Y)
        .value("Z", faultq::OpType::Z)
        .value("H", faultq::OpType::H)
        .value("S", faultq::OpType::S)
        .value("Sdg", faultq::OpType::Sdg)
        .value("T", faultq::OpType::T)
        .value("Rx", faultq::OpType::Rx)
        .value("Ry", faultq::OpType::Ry)
        .value("Rz", faultq::OpType::Rz)
        .value("CX", faultq::OpType::CX)
        .value("CZ", faultq::OpType::CZ)
        .value("SWAP", faultq::OpType::SWAP)
        .value("CCX", faultq::OpType::CCX)
        .value("M", faultq::OpType::M)
        .value("R", faultq::OpType::R)
        .value("MR", faultq::OpType::MR)
        .value("Depolarize1", faultq::OpType::Depolarize1)
        .value("Depolarize2", faultq::OpType::Depolarize2)
        .value("XError", faultq::OpType::XError)
        .value("ZError", faultq::OpType::ZError)
        .value("Erasure", faultq::OpType::Erasure)
        .value("Detector", faultq::OpType::Detector)
        .value("ObservableInclude", faultq::OpType::ObservableInclude)
        .value("Tick", faultq::OpType::Tick);

    nb::class_<faultq::Circuit>(m, "Circuit")
        .def(nb::init<uint32_t>(), "num_qubits"_a)
        .def_prop_ro("num_qubits", &faultq::Circuit::num_qubits)
        .def_prop_ro("num_measurements", &faultq::Circuit::num_measurements)
        .def_prop_ro("num_detectors", &faultq::Circuit::num_detectors)
        .def_prop_ro("is_clifford_only", &faultq::Circuit::is_clifford_only)
        .def("num_ops", [](const faultq::Circuit& c) { return c.ops().size(); })
        .def("x", &faultq::Circuit::x, "q"_a, nb::rv_policy::reference_internal)
        .def("y", &faultq::Circuit::y, "q"_a, nb::rv_policy::reference_internal)
        .def("z", &faultq::Circuit::z, "q"_a, nb::rv_policy::reference_internal)
        .def("h", &faultq::Circuit::h, "q"_a, nb::rv_policy::reference_internal)
        .def("s", &faultq::Circuit::s, "q"_a, nb::rv_policy::reference_internal)
        .def("sdg", &faultq::Circuit::sdg, "q"_a, nb::rv_policy::reference_internal)
        .def("t", &faultq::Circuit::t, "q"_a, nb::rv_policy::reference_internal)
        .def("rx", &faultq::Circuit::rx, "q"_a, "theta"_a, nb::rv_policy::reference_internal)
        .def("ry", &faultq::Circuit::ry, "q"_a, "theta"_a, nb::rv_policy::reference_internal)
        .def("rz", &faultq::Circuit::rz, "q"_a, "theta"_a, nb::rv_policy::reference_internal)
        .def("cx", &faultq::Circuit::cx, "control"_a, "target"_a, nb::rv_policy::reference_internal)
        .def("cz", &faultq::Circuit::cz, "q0"_a, "q1"_a, nb::rv_policy::reference_internal)
        .def("swap", &faultq::Circuit::swap, "q0"_a, "q1"_a, nb::rv_policy::reference_internal)
        .def("ccx", &faultq::Circuit::ccx, "c0"_a, "c1"_a, "target"_a,
             nb::rv_policy::reference_internal)
        .def("measure", &faultq::Circuit::measure, "q"_a, nb::rv_policy::reference_internal)
        .def("measure_all", &faultq::Circuit::measure_all, nb::rv_policy::reference_internal)
        .def("reset", &faultq::Circuit::reset, "q"_a, nb::rv_policy::reference_internal)
        .def("mr", &faultq::Circuit::mr, "q"_a, nb::rv_policy::reference_internal)
        .def("depolarize1", &faultq::Circuit::depolarize1, "q"_a, "p"_a,
             nb::rv_policy::reference_internal)
        .def("depolarize2", &faultq::Circuit::depolarize2, "q0"_a, "q1"_a, "p"_a,
             nb::rv_policy::reference_internal)
        .def("x_error", &faultq::Circuit::x_error, "q"_a, "p"_a, nb::rv_policy::reference_internal)
        .def("z_error", &faultq::Circuit::z_error, "q"_a, "p"_a, nb::rv_policy::reference_internal)
        .def("erasure", &faultq::Circuit::erasure, "q"_a, "p"_a, nb::rv_policy::reference_internal)
        .def("detector", &faultq::Circuit::detector, "rec_offsets"_a,
             "coords"_a = std::vector<double>{}, nb::rv_policy::reference_internal)
        .def("observable_include", &faultq::Circuit::observable_include, "observable_id"_a,
             "rec_offsets"_a, nb::rv_policy::reference_internal)
        .def("tick", &faultq::Circuit::tick, nb::rv_policy::reference_internal)
        .def("to_stim", &faultq::Circuit::to_stim);
}
