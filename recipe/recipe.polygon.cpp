// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "recipe.figure.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

constexpr double WHOLE = 100;

auto path(const PICTURE::Recipe &recipe) -> PATH::Path {
  const auto told = [&recipe](STRING::Hot id) {
    return double(VECTOR::number(recipe, id));
  };
  return PATH::turned(
    PATH::polygon(
      told("w"), told("h"), Whole(std::llround(told("sides"))),
      told("depth") / ::WHOLE),
    FIGURE::placing(recipe));
}

const Flag filed = VECTOR::offer(
  {{.name = FIGURE::POLYGON,
    .title = "polygon.title",
    .fields = FIGURE::boxed(
      {{.id = "sides", .least = 3, .most = 100, .resting = 5, .bend = 3},
       {.id = "depth", .least = 5, .most = 100, .resting = 100}})},
   ::path,
   FIGURE::pointed});

}  // namespace
