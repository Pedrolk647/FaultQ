#include <benchmark/benchmark.h>

#include "faultq/ir.hpp"
#include "faultq/prng.hpp"

static void BM_CircuitBuildAndStimExport(benchmark::State& state) {
    const auto n = static_cast<uint32_t>(state.range(0));
    for (auto _ : state) {
        faultq::Circuit c(n);
        for (uint32_t q = 0; q + 1 < n; ++q) {
            c.h(q).cx(q, q + 1).depolarize2(q, q + 1, 0.001);
        }
        auto text = c.to_stim();
        benchmark::DoNotOptimize(text);
    }
}
BENCHMARK(BM_CircuitBuildAndStimExport)->Range(8, 256);

static void BM_PrngNextU64(benchmark::State& state) {
    faultq::Prng rng(12345);
    for (auto _ : state) {
        auto v = rng.next_u64();
        benchmark::DoNotOptimize(v);
    }
}
BENCHMARK(BM_PrngNextU64);
