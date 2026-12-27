// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.blur.hpp"

namespace {
using namespace PHOTO;
namespace BLUR = RECIPE::BLUR;

constexpr Float BANDED = 20;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float radius =
    BLUR::shrunk(RECIPE::told(recipe, "radius"), place.level);
  return [radius](RECIPE::Reader &from, RECIPE::Field &to) {
    BLUR::gaussian(from, radius, to);
    if (radius > ::BANDED) BLUR::grained(to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "blur.gaussian",
      .title = "blur.gaussian.title",
      .fields =
        {{.id = "radius",
          .least = 0.1f,
          .most = 1000,
          .resting = 1,
          .places = 1,
          .bend = 3}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.blur",
   .rank = 10,
   .gather = ::gather});

}  // namespace
