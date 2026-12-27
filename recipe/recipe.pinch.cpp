// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.warp.hpp"

namespace {
using namespace PHOTO;

constexpr Float MILD = 0.8f;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float amount = RECIPE::told(recipe, "amount") / 100.0f;
  return RECIPE::warped(RECIPE::drawn(place.bounds, amount, RECIPE::pinched));
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "pinch",
      .title = "pinch.title",
      .fields = {{.id = "amount", .least = -100, .most = 100, .resting = 50}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.distort",
   .rank = 20,
   .gather = ::gather});

}  // namespace

auto PHOTO::RECIPE::pinched(Float radius, Float amount) -> Float {
  const Float left = 1.0f - radius * radius;
  const Float part = amount < 0.0f ? ::MILD * amount : amount;
  return radius * (1.0f + part * left * left);
}
