// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.figure.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

auto path(const PICTURE::Recipe &recipe) -> PATH::Path {
  return PATH::turned(
    PATH::rectangle(
      double(VECTOR::number(recipe, "w")), double(VECTOR::number(recipe, "h")),
      double(VECTOR::number(recipe, "radius"))),
    FIGURE::placing(recipe));
}

const Flag filed = VECTOR::offer(
  {{.name = FIGURE::RECTANGLE,
    .title = "rectangle.title",
    .fields =
      FIGURE::boxed(
        {{.id = "radius",
          .most = FIGURE::ROUND,
          .bend = 3,
          .reach = 500}})},
   ::path,
   FIGURE::turned});

}  // namespace
