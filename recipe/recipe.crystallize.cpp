// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>

#include "recipe.cells.hpp"

namespace {
using namespace PHOTO;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float cell =
    std::ldexp(RECIPE::told(recipe, "cell"), -int(place.level));
  return RECIPE::crystals(
    cell, std::uint32_t(std::llround(RECIPE::told(recipe, "chance"))));
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "crystallize",
      .title = "crystallize.title",
      .fields =
        {{.id = "cell", .least = 3, .most = 300, .resting = 10},
         {.id = "chance", .least = 0, .most = 65535, .resting = 1}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.pixelate",
   .rank = 20,
   .gather = ::gather});

}  // namespace
