// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "resample.look.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;

constexpr Float PLAIN = 1.02f;
using Weights = std::array<Float, SPREAD * 4 + 2>;

auto summed(
  const Block &block, const Taps &across, const Float *right, const Taps &down,
  const Float *below) -> Dot {
  const Dot *from = block.at(across.first, down.first);
  Dot sum{};
  for (Whole y = 0; y < down.count; ++y) {
    Dot row{};
    for (Whole x = 0; x < across.count; ++x) row += from[x] * right[x];
    sum += row * below[y];
    from += block.wide;
  }
  return sum;
}

auto width(Float step) -> double {
  return step < ::PLAIN ? 1 : std::min(step, Float(SPREAD));
}

}  // namespace

void PHOTO::RESAMPLE::sample(
  const Block &block, const Look &look, const Places &places, Reading reading,
  Dots &made) {
  const Float half = 1.0f / Float(Whole{1} << look.level);
  ::Weights right, below;
  for (Whole one = 0; one < made.size(); ++one) {
    made[one] = Dot{};
    if (look.part[one] <= 0) continue;
    const Taps across = weigh(
      reading, double(places.x[one]) * half - 0.5,
      ::width(look.across[one] * half), right.data());
    const Taps down = weigh(
      reading, double(places.y[one]) * half - 0.5,
      ::width(look.down[one] * half), below.data());
    made[one] =
      held(::summed(block, across, right.data(), down, below.data())) *
      look.part[one];
  }
}
