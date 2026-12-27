// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.figure.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

auto path(const PICTURE::Recipe &recipe) -> PATH::Path {
  return PATH::turned(
    PATH::ellipse(
      double(VECTOR::number(recipe, "w")), double(VECTOR::number(recipe, "h"))),
    FIGURE::placing(recipe));
}

const Flag filed = VECTOR::offer(
  {{.name = FIGURE::ELLIPSE,
    .title = "ellipse.title",
    .fields = FIGURE::boxed()},
   ::path,
   FIGURE::turned});

}  // namespace
