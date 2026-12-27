// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.median.hpp"

namespace {
using namespace PHOTO;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float radius =
    RECIPE::told(recipe, "radius") / Float(Whole{1} << place.level);
  return [radius](RECIPE::Reader &from, RECIPE::Field &to) {
    RECIPE::MEDIAN::gathered(from, radius, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "median",
      .title = "median.title",
      .fields =
        {{.id = "radius", .least = 1, .most = 100, .resting = 1, .bend = 3}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.noise",
   .rank = 40,
   .gather = ::gather});

}  // namespace
