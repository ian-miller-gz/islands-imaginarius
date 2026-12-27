// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.figure.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using SHEET::Field;

const Vector<Field> FIELDS = {
  {.id = "x", .least = -FIGURE::FAR, .most = FIGURE::FAR, .places = 1},
  {.id = "y", .least = -FIGURE::FAR, .most = FIGURE::FAR, .places = 1},
  {.id = "fill", .kind = SHEET::COLOUR},
  {.id = "stroke", .kind = SHEET::COLOUR, .needs = "width"},
  {.id = "width", .most = FIGURE::THICK, .bend = 3, .reach = 200},
  {.id = "side",
   .kind = SHEET::CHOICE,
   .resting = PATH::MIDDLE,
   .words = {"inside", "middle", "outside"}}};

auto path(const PICTURE::Recipe &recipe) -> PATH::Path {
  if (recipe.words.empty()) return {};
  const auto read = PATH::read(recipe.words.front());
  return PATH::turned(
    read.value_or(PATH::Path{}), PATH::Turn{
                                   .e = double(VECTOR::number(recipe, "x")),
                                   .f = double(VECTOR::number(recipe, "y"))});
}

const Flag filed = VECTOR::offer(
  {{.name = FIGURE::PATH, .title = "path.title", .fields = ::FIELDS},
   ::path,
   FIGURE::freed});

}  // namespace
