#include <gtest/gtest.h>

#include <cmath>
#include <stdexcept>

#include "faultq/ir.hpp"
#include "faultq/prng.hpp"

namespace {

TEST(CircuitIrTest, BuildsRepetitionSnippetAndExportsStim) {
    faultq::Circuit c(3);
    c.reset(0).reset(1).reset(2);
    c.cx(0, 1).cx(2, 1).depolarize2(2, 1, 0.005);
    c.mr(1).detector({-1}, {1.0, 0.0, 0.0});
    c.measure(0).observable_include(0, {-1});

    EXPECT_EQ(c.num_qubits(), 3U);
    EXPECT_EQ(c.num_measurements(), 2U);
    EXPECT_EQ(c.num_detectors(), 1U);
    EXPECT_TRUE(c.is_clifford_only());

    const std::string stim_text = c.to_stim();
    EXPECT_NE(stim_text.find("CX 0 1"), std::string::npos);
    EXPECT_NE(stim_text.find("DEPOLARIZE2(0.005) 2 1"), std::string::npos);
    EXPECT_NE(stim_text.find("DETECTOR(1, 0, 0) rec[-1]"), std::string::npos);
    EXPECT_NE(stim_text.find("OBSERVABLE_INCLUDE(0) rec[-1]"), std::string::npos);
}

TEST(CircuitIrTest, RejectsInvalidInputsAndNonCliffordStimExport) {
    EXPECT_THROW(faultq::Circuit(0), std::invalid_argument);

    faultq::Circuit c(2);
    EXPECT_THROW(c.h(2), std::out_of_range);
    EXPECT_THROW(c.cx(0, 0), std::invalid_argument);
    EXPECT_THROW(c.depolarize1(0, -0.1), std::invalid_argument);
    EXPECT_THROW(c.detector({-1}), std::out_of_range);

    c.t(0);
    EXPECT_FALSE(c.is_clifford_only());
    EXPECT_THROW((void)c.to_stim(), std::runtime_error);
}

TEST(PrngTest, DeterministicAcrossRunsAndValidUniformRange) {
    faultq::Prng rng1(42);
    faultq::Prng rng2(42);

    for (int i = 0; i < 1000; ++i) {
        EXPECT_EQ(rng1.next_u64(), rng2.next_u64());
        const double u = rng1.next_uniform();
        EXPECT_GE(u, 0.0);
        EXPECT_LT(u, 1.0);
        (void)rng2.next_uniform();
    }

    const double inv_log1mp = 1.0 / std::log(1.0 - 0.01);
    double sum = 0.0;
    constexpr int kSamples = 20000;
    for (int i = 0; i < kSamples; ++i) {
        sum += static_cast<double>(rng1.geometric_skip(inv_log1mp));
    }
    const double mean = sum / kSamples;
    // Expected mean of geometric(p=0.01) failures before success is (1 - p) / p = 99.0
    EXPECT_NEAR(mean, 99.0, 4.0);
}

}  // namespace
