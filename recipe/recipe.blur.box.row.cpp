// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.blur.hpp"

namespace {
using namespace PHOTO;
namespace BLUR = RECIPE::BLUR;

constexpr Float WIDE = 20;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float radius =
    BLUR::shrunk(RECIPE::told(recipe, "radius"), place.level);
  return [radius](RECIPE::Reader &from, RECIPE::Field &to) {
    BLUR::box(from, radius, to);
    if (radius > ::WIDE) BLUR::grained(to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "blur.box",
      .title = "blur.box.title",
      .fields =
        {{.id = "radius", .least = 1, .most = 1000, .resting = 5, .bend = 3}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.blur",
   .rank = 20,
   .gather = ::gather});

}  // namespace
