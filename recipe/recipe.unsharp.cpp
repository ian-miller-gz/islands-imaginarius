// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.sharpen.hpp"

namespace {
using namespace PHOTO;
namespace BLUR = RECIPE::BLUR;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float radius =
    BLUR::shrunk(RECIPE::told(recipe, "radius"), place.level);
  const RECIPE::SHARPEN::Mask mask{
    RECIPE::told(recipe, "amount") / 100.0f, RECIPE::told(recipe, "threshold")};
  return [radius, mask](RECIPE::Reader &from, RECIPE::Field &to) {
    RECIPE::Field soft = to, sharp;
    BLUR::gaussian(from, radius, soft);
    RECIPE::read(from, 0, to.window, sharp);
    RECIPE::SHARPEN::beside(sharp, soft, mask, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "unsharp",
      .title = "unsharp.title",
      .fields =
        {{.id = "amount", .least = 1, .most = 500, .resting = 50},
         {.id = "radius",
          .least = 0.1f,
          .most = 250,
          .resting = 1,
          .places = 1,
          .bend = 3},
         {.id = "threshold", .least = 0, .most = 255, .resting = 0}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.sharpen",
   .rank = 20,
   .gather = ::gather});

}  // namespace
