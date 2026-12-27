// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>
#include <numbers>

#include "recipe.warp.hpp"

namespace {
using namespace PHOTO;

constexpr Float QUARTER = std::numbers::pi_v<Float> / 2.0f;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float amount = RECIPE::told(recipe, "amount") / 100.0f;
  return RECIPE::warped(RECIPE::drawn(place.bounds, amount, RECIPE::swelled));
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "spherize",
      .title = "spherize.title",
      .fields = {{.id = "amount", .least = -100, .most = 100, .resting = 100}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.distort",
   .rank = 30,
   .gather = ::gather});

}  // namespace

auto PHOTO::RECIPE::swelled(Float radius, Float amount) -> Float {
  if (amount == 0.0f) return radius;
  if (amount > 0.0f)
    return (1.0f - amount) * radius + amount * std::asin(radius) / ::QUARTER;
  return (1.0f + amount) * radius - amount * std::sin(::QUARTER * radius);
}
