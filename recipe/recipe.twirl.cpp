// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>
#include <numbers>

#include "recipe.warp.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Spot;

constexpr Float DEGREE = std::numbers::pi_v<Float> / 180.0f;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float angle = RECIPE::told(recipe, "angle") * ::DEGREE;
  return RECIPE::warped(
    [oval = RECIPE::oval(place.bounds), angle](Spot at) -> Spot {
      const auto [from, radius] = RECIPE::seat(oval, at);
      if (radius >= 1.0f) return at;
      const Float turn = angle * (1.0f - radius) * (1.0f - radius);
      const Float cosine = std::cos(turn), sine = std::sin(turn);
      const Spot to = {
        from.x * cosine + from.y * sine, from.y * cosine - from.x * sine};
      return RECIPE::moved(oval, at, from, to);
    });
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "twirl",
      .title = "twirl.title",
      .fields = {{.id = "angle", .least = -999, .most = 999, .resting = 50}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.distort",
   .rank = 10,
   .gather = ::gather});

}  // namespace
