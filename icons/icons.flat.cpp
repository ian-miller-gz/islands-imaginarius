// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "icons.internal.hpp"

namespace {
using namespace PHOTO::ICONS;

constexpr Whole BENDS = 8;
constexpr Float DEGREES = 15;
constexpr Float HALF = 180;

auto between(Spot from, Spot to, Float along) -> Spot {
  return {std::lerp(from.x, to.x, along), std::lerp(from.y, to.y, along)};
}

}  // namespace

void PHOTO::ICONS::bend(Line &line, Spot first, Spot second, Spot end) {
  const Spot start = line.back();
  for (Whole step = 1; step <= ::BENDS; ++step) {
    const Float along = Float(step) / ::BENDS;
    const Spot middle = ::between(first, second, along);
    const Spot early = ::between(::between(start, first, along), middle, along);
    const Spot late = ::between(middle, ::between(second, end, along), along);
    line.push_back(::between(early, late, along));
  }
}

void PHOTO::ICONS::turn(
  Line &line, Spot centre, Spot radii, Float from, Float to) {
  const Whole steps = std::max(1.f, std::ceil(std::abs(to - from) / ::DEGREES));
  for (Whole step = 0; step <= steps; ++step) {
    const Float angle = std::lerp(from, to, Float(step) / Float(steps)) *
                        std::numbers::pi_v<Float> / ::HALF;
    line.push_back(
      {centre.x + radii.x * std::cos(angle),
       centre.y + radii.y * std::sin(angle)});
  }
}
