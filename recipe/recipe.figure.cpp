// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.figure.hpp"

#include <cmath>
#include <numbers>

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using SHEET::Field;

constexpr double HALF = 180;
constexpr double EVEN = 0.01;

auto common() -> const Vector<Field> & {
  static const Vector<Field> fields = {
    {.id = "x", .least = -FIGURE::FAR, .most = FIGURE::FAR, .places = 1},
    {.id = "y", .least = -FIGURE::FAR, .most = FIGURE::FAR, .places = 1},
    {.id = "w", .most = FIGURE::FAR, .resting = 100, .places = 1, .bend = 3},
    {.id = "h", .most = FIGURE::FAR, .resting = 100, .places = 1, .bend = 3},
    {.id = "angle", .least = -180, .most = 180, .places = 1},
    {.id = "fill", .kind = SHEET::COLOUR},
    {.id = "stroke", .kind = SHEET::COLOUR, .needs = "width"},
    {.id = "width", .most = FIGURE::THICK, .bend = 3, .reach = 200},
    {.id = "side",
     .kind = SHEET::CHOICE,
     .words = {"inside", "middle", "outside"}}};
  return fields;
}

}  // namespace

auto PHOTO::RECIPE::FIGURE::boxed(const Vector<SHEET::Field> &own)
  -> Vector<SHEET::Field> {
  Vector<SHEET::Field> fields = ::common();
  fields.insert(fields.end(), own.begin(), own.end());
  return fields;
}

auto PHOTO::RECIPE::FIGURE::placing(const PICTURE::Recipe &recipe)
  -> PHOTO::PATH::Turn {
  const auto told = [&recipe](STRING::Hot id) {
    return double(VECTOR::number(recipe, id));
  };
  const double angle = told("angle") * std::numbers::pi / ::HALF;
  const double a = std::cos(angle), b = std::sin(angle);
  const double x = told("w") / 2, y = told("h") / 2;
  return {
    a, b, -b, a, told("x") + x - a * x + b * y, told("y") + y - b * x - a * y};
}

auto PHOTO::RECIPE::FIGURE::scale(const PHOTO::PATH::Turn &turn) -> Scale {
  const double one = std::hypot(turn.a, turn.b);
  const double other = std::hypot(turn.c, turn.d);
  const double lean = std::abs(turn.a * turn.c + turn.b * turn.d);
  const double most = std::max(one, other);
  return {
    std::sqrt(std::abs(turn.a * turn.d - turn.b * turn.c)),
    std::abs(one - other) <= ::EVEN * most && lean <= ::EVEN * one * other};
}

auto PHOTO::RECIPE::FIGURE::joined(
  const PHOTO::PATH::Turn &first, const PHOTO::PATH::Turn &second)
  -> PHOTO::PATH::Turn {
  const auto &[a, b, c, d, e, f] = second;
  return {a * first.a + c * first.b,     b * first.a + d * first.b,
          a * first.c + c * first.d,     b * first.c + d * first.d,
          a * first.e + c * first.f + e, b * first.e + d * first.f + f};
}
