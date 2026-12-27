// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.blur.hpp"
#include "recipe.shadows.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;

constexpr Float NEAR = 16.0f;
constexpr Float FLAT = 0.01f;
constexpr Float LEAST = 1e-6f;
constexpr Whole HALVINGS = 6;

auto coarser(Float radius) -> Whole {
  Whole times = 0;
  while (times < ::HALVINGS && radius >= ::NEAR * Float(Whole{2} << times))
    ++times;
  return times;
}

void squared(Field &field) {
  for (Whole at = 0; at < field.alpha.size(); ++at) {
    const Float sum =
      0.30f * field.red[at] + 0.59f * field.green[at] + 0.11f * field.blue[at];
    field.red[at] = sum;
    field.green[at] = sum * sum / std::max(field.alpha[at], ::LEAST);
    field.blue[at] = 0.0f;
  }
}

void fitted(Field &field) {
  for (Whole at = 0; at < field.alpha.size(); ++at) {
    const Float weight = field.alpha[at], part = std::max(weight, ::LEAST);
    const Float mean = field.red[at] / part;
    const Float spread = std::max(field.green[at] / part - mean * mean, 0.0f);
    const Float slope = spread / (spread + ::FLAT);
    field.red[at] = slope * weight;
    field.green[at] = mean * (1.0f - slope) * weight;
  }
}

}  // namespace

auto PHOTO::RECIPE::SHADOWS::light(
  Reader &from, const Field &sharp, Float radius) -> Vector<Float> {
  const Whole times = ::coarser(radius);
  const Float rest = radius / Float(Whole{1} << times);
  const auto mean = [rest](BLUR::Plane &plane) { BLUR::box(plane, rest); };
  const Whole halo = 2 * Whole(rest) + 4;
  Field near, lines = sharp;
  BLUR::coarse(from, times, BLUR::grown(sharp.window, times, halo), near);
  ::squared(near);
  BLUR::each(near, mean);
  ::fitted(near);
  BLUR::each(near, mean);
  BLUR::enlarged(near, times, lines);
  Vector<Float> made(sharp.alpha.size());
  for (Whole at = 0; at < made.size(); ++at) {
    const Float own =
      0.30f * sharp.red[at] + 0.59f * sharp.green[at] + 0.11f * sharp.blue[at];
    const Float bright = own / std::max(sharp.alpha[at], ::LEAST);
    const Float part = std::max(lines.alpha[at], ::LEAST);
    made[at] =
      std::clamp((lines.red[at] * bright + lines.green[at]) / part, 0.0f, 1.0f);
  }
  return made;
}
