// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.figure.hpp"
#include "tools.reshape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::RESHAPE;
using PATH::Point;
namespace DRAWN = RECIPE::FIGURE;

constexpr double REACH = 8, AROUND = 26, INSET = 14;

auto told(const PICTURE::Recipe &recipe, STRING::Hot id) -> double {
  return double(RECIPE::VECTOR::number(recipe, id));
}

auto away(Point one, Point other) -> double {
  return std::hypot(one.x - other.x, one.y - other.y);
}

auto lined(const PICTURE::Recipe &recipe, Point at, double unit) -> Grip {
  const double first = ::away(at, end(recipe, FIRST));
  const double last = ::away(at, end(recipe, LAST));
  if (std::min(first, last) > ::REACH * unit) return {};
  return {first < last ? FIRST : LAST};
}

auto boxed(const PICTURE::Recipe &recipe, Point at, double unit) -> Grip {
  const TOOLS::HANDLES::Box box = TOOLS::RESHAPE::box(recipe);
  const TOOLS::HANDLES::Part part =
    TOOLS::HANDLES::grip(box, {at.x, at.y}, unit);
  if (part < TOOLS::HANDLES::INSIDE) return {BOX, part};
  if (part != TOOLS::HANDLES::OUTSIDE) return {};
  for (const RESAMPLE::Spot &corner : box.corners)
    if (::away(at, {corner.x, corner.y}) <= ::AROUND * unit)
      return {TURN, TOOLS::HANDLES::OUTSIDE};
  return {};
}

}  // namespace

auto PHOTO::TOOLS::RESHAPE::knob(const PICTURE::Recipe &recipe, double least)
  -> Point {
  const double w = ::told(recipe, "w"), h = ::told(recipe, "h");
  const double most = std::min(w, h) / 2;
  const double in =
    std::min(std::max(::told(recipe, "radius"), least * ::INSET), most);
  return PATH::turned(Point{in, in}, DRAWN::placing(recipe));
}

auto PHOTO::TOOLS::RESHAPE::rounded(const PICTURE::Rule &rule, Point by)
  -> PICTURE::Rule {
  const PATH::Turn turn = DRAWN::placing(*rule);
  const double x = turn.a * by.x + turn.b * by.y;
  const double y = turn.c * by.x + turn.d * by.y;
  const double most = std::min(::told(*rule, "w"), ::told(*rule, "h")) / 2;
  const double stood = std::min(::told(*rule, "radius"), most);
  const double radius = std::clamp(stood + (x + y) / 2, 0.0, most);
  return RECIPE::VECTOR::with(rule, "radius", {Float(std::round(radius))});
}

auto PHOTO::TOOLS::RESHAPE::end(const PICTURE::Recipe &recipe, Hold which)
  -> Point {
  const Point first{::told(recipe, "x"), ::told(recipe, "y")};
  if (which == FIRST) return first;
  return {first.x + ::told(recipe, "w"), first.y + ::told(recipe, "h")};
}

auto PHOTO::TOOLS::RESHAPE::ended(
  const PICTURE::Rule &rule, Hold which, Point at, Flag even)
  -> PICTURE::Rule {
  const auto [x, y, w, h] = TOOLS::FIGURE::lined(
    end(*rule, which == FIRST ? LAST : FIRST), at, {.even = even},
    ::told(*rule, "thickness"));
  if (w == 0 && h == 0) return rule;
  PICTURE::Rule made = rule;
  const std::pair<STRING::Hot, double> numbers[] = {
    {"x", x}, {"y", y}, {"w", w}, {"h", h}};
  for (const auto &[id, value] : numbers)
    made = RECIPE::VECTOR::with(made, id, {Float(value)});
  return made;
}

auto PHOTO::TOOLS::RESHAPE::grip(
  const PICTURE::Recipe &recipe, Point at, double unit) -> Grip {
  if (!held(recipe)) return {};
  if (recipe.name == DRAWN::LINE) return ::lined(recipe, at, unit);
  const Grip grip = ::boxed(recipe, at, unit);
  if (grip.hold == BOX || recipe.name != DRAWN::RECTANGLE) return grip;
  const Flag round = ::away(at, knob(recipe, unit)) <= ::REACH * unit;
  return round ? Grip{ROUND} : grip;
}
