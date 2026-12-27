// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.pixel.hpp"
#include "recipe.shadows.hpp"

namespace {
using namespace PHOTO;
using RECIPE::SHADOWS::Lift;
using RECIPE::TONE::Three;

constexpr Float STRONG = 1.5f;
constexpr Float FOOT = 0.05f;
constexpr Float LEAST = 0.01f;

auto smooth(Float part) -> Float {
  const Float held = std::clamp(part, 0.0f, 1.0f);
  return held * held * (3.0f - 2.0f * held);
}

auto bend(const Lift &by, Float light) -> Float {
  const Float dark = ::smooth(1.0f - light / by.tone);
  const Float bright = ::smooth(1.0f - (1.0f - light) / by.tone);
  const Float turn = by.highlights * bright - by.shadows * dark;
  return turn == 0.0f ? 0.0f : std::exp2(::STRONG * turn) - 1.0f;
}

auto lifted(const Three &one, Float bend, Float colour) -> Three {
  const Float own = RECIPE::PIXEL::light(one);
  const Float gain = std::pow((own + ::FOOT) / (1.0f + ::FOOT), bend);
  const Float more = std::fabs(gain - 1.0f) / std::max(gain, 1.0f);
  const Float light = own * gain, spread = gain * (1.0f + colour * more);
  return RECIPE::PIXEL::clipped(
    RECIPE::PIXEL::scaled(one, spread, light - own * spread), light);
}

}  // namespace

void PHOTO::RECIPE::SHADOWS::lift(
  const Vector<Float> &light, const Field &from, const Lift &by, Field &to) {
  Lift held = by;
  held.tone = std::max(held.tone, ::LEAST);
  to.alpha = from.alpha;
  for (Whole at = 0; at < light.size(); ++at) {
    const Float alpha = from.alpha[at];
    const Float bend = alpha > 0.0f ? ::bend(held, light[at]) : 0.0f;
    Three one{from.red[at], from.green[at], from.blue[at]};
    if (bend != 0.0f)
      one = RECIPE::PIXEL::scaled(
        ::lifted(RECIPE::PIXEL::scaled(one, 1.0f / alpha), bend, held.colour),
        alpha);
    to.red[at] = one.red;
    to.green[at] = one.green;
    to.blue[at] = one.blue;
  }
}
