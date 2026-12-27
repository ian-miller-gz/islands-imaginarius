// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>
#include <numbers>

#include "recipe.warp.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Spot;

constexpr Float LEAST = 8;
constexpr Float TURN = 2.0f * std::numbers::pi_v<Float>;

auto wave(Float turns) -> Float {
  return std::sin((turns - std::floor(turns)) * ::TURN);
}

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float length =
    std::ldexp(::LEAST, int(RECIPE::told(recipe, "size")) - int(place.level));
  const Float height = length / 8.0f * RECIPE::told(recipe, "amount") / 100.0f;
  return RECIPE::warped([length, height](Spot at) -> Spot {
    return {
      at.x + height * ::wave(at.y / length),
      at.y + height * ::wave(at.x / length)};
  });
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "ripple",
      .title = "ripple.title",
      .fields =
        {{.id = "amount", .least = -999, .most = 999, .resting = 100},
         {.id = "size",
          .kind = SHEET::CHOICE,
          .resting = 1,
          .words = {"small", "medium", "large"}}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.distort",
   .rank = 40,
   .gather = ::gather});

}  // namespace
