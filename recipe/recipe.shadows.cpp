// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.shadows.hpp"

#include "recipe.blur.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float radius =
    RECIPE::BLUR::shrunk(RECIPE::told(recipe, "radius"), place.level);
  const RECIPE::SHADOWS::Lift by{
    RECIPE::READ::part(recipe, "shadows"),
    RECIPE::READ::part(recipe, "highlights"),
    RECIPE::READ::part(recipe, "tone"), RECIPE::READ::part(recipe, "colour")};
  return [radius, by](RECIPE::Reader &from, RECIPE::Field &to) {
    RECIPE::Field sharp;
    RECIPE::read(from, 0, to.window, sharp);
    RECIPE::SHADOWS::lift(
      RECIPE::SHADOWS::light(from, sharp, radius), sharp, by, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "shadows",
      .title = "shadows.title",
      .fields =
        {{.id = "shadows", .resting = 35},
         {.id = "highlights"},
         {.id = "tone", .resting = 50},
         {.id = "radius", .most = 250, .resting = 30, .bend = 3},
         {.id = "colour", .least = -100, .resting = 20}}},
   .use = RECIPE::SPREAD,
   .menu = "image.adjust",
   .rank = 310,
   .gather = ::gather});

}  // namespace
