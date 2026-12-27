// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>
#include <numbers>

#include "recipe.cells.hpp"

namespace {
using namespace PHOTO;

constexpr Float TOUCHING = std::numbers::pi_v<Float> / 4.0f;
constexpr Whole HALVED = 18;

auto covered(Float radius) -> Float {
  const Float round = std::numbers::pi_v<Float> * radius * radius;
  if (radius <= 0.5f) return round;
  const Float chord = std::sqrt(radius * radius - 0.25f);
  const Float beyond =
    radius * radius * std::acos(0.5f / radius) - 0.5f * chord;
  return round - 4.0f * beyond;
}

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  return RECIPE::screened(
    std::ldexp(RECIPE::told(recipe, "radius"), -int(place.level)));
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "halftone",
      .title = "halftone.title",
      .fields = {{.id = "radius", .least = 4, .most = 127, .resting = 8}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.pixelate",
   .rank = 30,
   .gather = ::gather});

}  // namespace

auto PHOTO::RECIPE::dotted(Float part) -> Float {
  if (part <= 0.0f) return 0.0f;
  if (part <= ::TOUCHING) return 0.5f * std::sqrt(part / ::TOUCHING);
  Float least = 0.5f, most = std::numbers::sqrt2_v<Float> / 2.0f;
  if (part >= 1.0f) return most;
  for (Whole turn = 0; turn < ::HALVED; ++turn) {
    const Float middle = (least + most) / 2.0f;
    (::covered(middle) < part ? least : most) = middle;
  }
  return most;
}
