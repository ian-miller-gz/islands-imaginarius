// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.reshape.hpp"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <numbers>
#include <utility>

namespace {
using namespace PHOTO;
using RESAMPLE::Spot;
using TOOLS::HANDLES::Box;
namespace DRAWN = RECIPE::FIGURE;

constexpr double HALF = 180;

auto told(const PICTURE::Recipe &recipe, STRING::Hot id) -> double {
  return double(RECIPE::VECTOR::number(recipe, id));
}

auto with(
  PICTURE::Rule rule,
  std::initializer_list<std::pair<STRING::Hot, double>> numbers)
  -> PICTURE::Rule {
  for (const auto &[id, value] : numbers)
    rule = RECIPE::VECTOR::with(rule, id, {Float(value)});
  return rule;
}

auto spot(PATH::Point at) -> Spot { return {at.x, at.y}; }

auto middle(const Box &box) -> Spot {
  const auto &[one, two, three, four] = box.corners;
  return {(one.x + three.x) / 2, (one.y + three.y) / 2};
}

void settle(double &at, double &length) {
  const double from = std::round(at), to = std::round(at + length);
  length = std::max(to - from, 1.0);
  at = from;
}

}  // namespace

auto PHOTO::TOOLS::RESHAPE::held(const PICTURE::Recipe &recipe) -> Flag {
  return recipe.name == DRAWN::RECTANGLE || recipe.name == DRAWN::ELLIPSE ||
         recipe.name == DRAWN::POLYGON || recipe.name == DRAWN::LINE;
}

auto PHOTO::TOOLS::RESHAPE::box(const PICTURE::Recipe &recipe) -> Box {
  const double w = ::told(recipe, "w"), h = ::told(recipe, "h");
  const PATH::Turn turn = DRAWN::placing(recipe);
  const auto at = [&](double x, double y) {
    return ::spot(PATH::turned(PATH::Point{x, y}, turn));
  };
  return {{{at(0, 0), at(w, 0), at(w, h), at(0, h)}}, at(w / 2, h / 2)};
}

auto PHOTO::TOOLS::RESHAPE::sized(const PICTURE::Rule &rule, const Box &pulled)
  -> PICTURE::Rule {
  const auto &[one, two, three, four] = pulled.corners;
  double angle = ::told(*rule, "angle");
  const double lean = angle * std::numbers::pi / ::HALF;
  const double a = std::cos(lean), b = std::sin(lean);
  double w = std::abs((two.x - one.x) * a + (two.y - one.y) * b);
  const double down = (four.y - one.y) * a - (four.x - one.x) * b;
  double h = std::abs(down);
  const Spot heart = ::middle(pulled);
  double x = heart.x - w / 2, y = heart.y - h / 2;
  if (angle == 0) ::settle(x, w), ::settle(y, h);
  if (down < 0 && rule->name == DRAWN::POLYGON)
    angle = std::remainder(angle + ::HALF, 2 * ::HALF);
  return ::with(rule, {{"x", x}, {"y", y}, {"w", w}, {"h", h}, {"angle", angle}});
}

auto PHOTO::TOOLS::RESHAPE::leaned(const PICTURE::Rule &rule, const Box &pulled)
  -> PICTURE::Rule {
  const auto &[one, two, three, four] = pulled.corners;
  const double angle =
    std::atan2(two.y - one.y, two.x - one.x) * ::HALF / std::numbers::pi;
  return ::with(rule, {{"angle", std::round(angle * 10) / 10}});
}
