// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include "recipe.figure.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using SHEET::Field;

auto side(STRING::Hot id, Float resting) -> Field {
  return {
    .id = id,
    .least = -FIGURE::FAR,
    .most = FIGURE::FAR,
    .resting = resting,
    .places = 1};
}

auto told(const PICTURE::Recipe &recipe, STRING::Hot id) -> double {
  return double(VECTOR::number(recipe, id));
}

auto path(const PICTURE::Recipe &recipe) -> PATH::Path {
  return PATH::turned(
    PATH::line(
      ::told(recipe, "w"), ::told(recipe, "h"), ::told(recipe, "thickness")),
    {.e = ::told(recipe, "x"), .f = ::told(recipe, "y")});
}

auto turned(const PICTURE::Rule &rule, const PATH::Turn &turn)
  -> PICTURE::Rule {
  const double w = ::told(*rule, "w"), h = ::told(*rule, "h");
  const PATH::Point first =
    PATH::turned(PATH::Point{::told(*rule, "x"), ::told(*rule, "y")}, turn);
  const double x = turn.a * w + turn.c * h, y = turn.b * w + turn.d * h;
  const double by = FIGURE::scale(turn).by, length = std::hypot(x, y);
  const double wide = length > 0 ? by * by * std::hypot(w, h) / length : by;
  const std::pair<STRING::Hot, double> numbers[] = {
    {"x", first.x},
    {"y", first.y},
    {"w", x},
    {"h", y},
    {"thickness", ::told(*rule, "thickness") * wide}};
  PICTURE::Rule made = rule;
  for (const auto &[id, value] : numbers)
    made = VECTOR::with(made, id, {Float(value)});
  return made;
}

const Flag filed = VECTOR::offer(
  {{.name = FIGURE::LINE,
    .title = "line.title",
    .fields =
      {::side("x", 0),
       ::side("y", 0),
       ::side("w", 100),
       ::side("h", 0),
       {.id = "thickness",
        .least = 1,
        .most = FIGURE::THICK,
        .resting = 4,
        .bend = 3},
       {.id = "fill", .kind = SHEET::COLOUR}}},
   ::path,
   ::turned});

}  // namespace
