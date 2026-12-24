#pragma once

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>

namespace faultq {

/// Portable, deterministic 256-bit PRNG (xoshiro256++ seeded via splitmix64).
/// Guarantees bit-identical sequences across GCC, Clang, MSVC, and WASM (see ADR-002).
class Prng {
  public:
    explicit constexpr Prng(uint64_t seed = 0x5EED123456789ABCULL) noexcept {
        uint64_t z = seed;
        for (uint64_t& lane : state_) {
            z += 0x9E3779B97F4A7C15ULL;
            uint64_t x = z;
            x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
            x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
            lane = x ^ (x >> 31);
        }
    }

    [[nodiscard]] constexpr uint64_t next_u64() noexcept {
        const uint64_t result = std::rotl(state_[0] + state_[3], 23) + state_[0];
        const uint64_t t = state_[1] << 17;

        state_[2] ^= state_[0];
        state_[3] ^= state_[1];
        state_[1] ^= state_[2];
        state_[0] ^= state_[3];

        state_[2] ^= t;
        state_[3] = std::rotl(state_[3], 45);
        return result;
    }

    /// Uniform double in [0, 1) with exact 53-bit significand precision.
    [[nodiscard]] constexpr double next_uniform() noexcept {
        constexpr double kInv2Pow53 = 1.0 / 9007199254740992.0;  // 2^-53
        return static_cast<double>(next_u64() >> 11) * kInv2Pow53;
    }

    /// Returns number of failures before the next Bernoulli(p) success, given
    /// precomputed inv_log1mp = 1.0 / std::log(1.0 - p). Enables O(p * N) rare-error sampling.
    [[nodiscard]] uint64_t geometric_skip(double inv_log1mp) noexcept {
        // Ensure u in (0, 1] so log(u) is finite.
        const double u = 1.0 - next_uniform();
        const double raw = std::floor(std::log(u) * inv_log1mp);
        if (raw <= 0.0) {
            return 0;
        }
        if (raw >= static_cast<double>(std::numeric_limits<uint64_t>::max() / 2)) {
            return std::numeric_limits<uint64_t>::max() / 2;
        }
        return static_cast<uint64_t>(raw);
    }

  private:
    std::array<uint64_t, 4> state_{};
};

}  // namespace faultq
