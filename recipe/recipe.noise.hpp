// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <cstdint>

#include <common.hpp>

namespace PHOTO::RECIPE::NOISE {

constexpr Whole LONG = 64;
using Run = std::array<Float, LONG>;

enum Spread { UNIFORM, GAUSSIAN };

struct Grain {
  Float scale = 0;
  std::uint32_t seed = 0;
  Spread spread = UNIFORM;
};

void drawn(const Grain &grain, std::uint32_t x, std::uint32_t y, Run &to);

}  // namespace PHOTO::RECIPE::NOISE
