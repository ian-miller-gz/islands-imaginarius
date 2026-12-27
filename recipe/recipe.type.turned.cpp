// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <numbers>
#include <optional>
#include <utility>

#include "recipe.figure.hpp"
#include "recipe.type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

constexpr double HALF = 180;
constexpr Float PART = 100;

auto reader(const PICTURE::Recipe &recipe) {
  return [&recipe](STRING::Hot id) { return double(RECIPE::told(recipe, id)); };
}

struct Way {
  double angle = 0, scale = 1, stretch = 1, slant = 0;
};

auto parted(const PATH::Turn &turn) -> std::optional<Way> {
  const double area = turn.a * turn.d - turn.b * turn.c;
  const double wide = std::hypot(turn.a, turn.b);
  if (wide <= 0 || area == 0) return std::nullopt;
  const double sign = area < 0 ? -1 : 1;
  const double x = turn.a / wide * sign, y = turn.b / wide * sign;
  const double scale = std::abs(area) / wide;
  return Way{
    std::atan2(y, x), scale, wide * sign / scale,
    (x * turn.c + y * turn.d) / scale};
}

}  // namespace

auto PHOTO::RECIPE::LETTERS::turned(
  const PICTURE::Rule &rule, const PATH::Turn &turn) -> PICTURE::Rule {
  const PATH::Turn all = FIGURE::joined(LETTERS::turn(*rule), turn);
  const std::optional<Way> way = ::parted(all);
  if (!way) return nullptr;
  const auto told = ::reader(*rule);
  const std::pair<STRING::Hot, double> numbers[] = {
    {"x", all.e},
    {"y", all.f},
    {"angle", way->angle * ::HALF / std::numbers::pi},
    {"size", told("size") * way->scale},
    {"leading", told("leading") * way->scale},
    {"wide", told("wide") * way->scale},
    {"stretch", way->stretch * double(::PART)},
    {"slant", way->slant * double(::PART)}};
  PICTURE::Rule made = rule;
  for (const auto &[id, value] : numbers)
    made = VECTOR::with(made, id, {Float(value)});
  return made;
}

auto PHOTO::RECIPE::LETTERS::turn(const PICTURE::Recipe &recipe) -> PATH::Turn {
  const double angle =
    double(RECIPE::told(recipe, "angle")) * std::numbers::pi / ::HALF;
  const double along = std::cos(angle), down = std::sin(angle);
  const double wide = double(RECIPE::told(recipe, "stretch") / ::PART);
  const double lean = double(RECIPE::told(recipe, "slant") / ::PART);
  return {
    along * wide,
    down * wide,
    along * lean - down,
    down * lean + along,
    double(RECIPE::told(recipe, "x")),
    double(RECIPE::told(recipe, "y"))};
}
