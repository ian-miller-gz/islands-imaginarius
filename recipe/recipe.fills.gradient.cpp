// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <memory>
#include <numbers>

#include "recipe.fills.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::GRADIENT;
namespace FILLS = RECIPE::FILLS;

constexpr Float HALF = 180.0f, NORTH = 90.0f;
constexpr Float DEGREE = std::numbers::pi_v<Float> / HALF;

auto kernel(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  const auto shades = std::make_shared<const Shades>(RECIPE::GRADIENT::shades(
    RECIPE::READ::ramp(recipe, "colours"),
    RECIPE::READ::ticked(recipe, "reverse"), true));
  return [shades, ends = FILLS::ends(recipe, place.size),
          form = Form(RECIPE::told(recipe, "form")),
          dither = RECIPE::READ::ticked(recipe, "dither")](
           const RECIPE::Field &, RECIPE::Field &to) {
    lay(*shades, form, ends, dither, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = FILLS::GRADIENT,
      .title = "fill.gradient.title",
      .fields =
        {{.id = "colours", .kind = SHEET::RAMP},
         {.id = "form",
          .kind = SHEET::MARKS,
          .words = {"linear", "radial", "angle", "reflected", "diamond"}},
         {.id = "angle", .least = -::HALF, .most = ::HALF, .resting = ::NORTH},
         {.id = "scale",
          .least = 10,
          .most = 1000,
          .resting = 100,
          .bend = 3},
         {.id = "reverse", .kind = SHEET::TICK, .most = 1},
         {.id = "dither", .kind = SHEET::TICK, .most = 1, .resting = 1}}},
   .use = RECIPE::MAKE,
   .kernel = ::kernel});

}  // namespace

auto PHOTO::RECIPE::FILLS::ends(
  const PICTURE::Recipe &recipe, PICTURE::Size size) -> Ends {
  const Float angle = told(recipe, "angle") * ::DEGREE;
  const Float w = Float(size.w) / 2.0f, h = Float(size.h) / 2.0f;
  const Float east = std::cos(angle), south = -std::sin(angle);
  const Float half = (w * std::fabs(east) + h * std::fabs(south)) *
                     READ::part(recipe, "scale");
  const Float x = east * half, y = south * half;
  if (Form(told(recipe, "form")) == LINEAR) return {w - x, h - y, w + x, h + y};
  return {w, h, w + x, h + y};
}

auto PHOTO::RECIPE::FILLS::turned(
  const PICTURE::Rule &rule, const PATH::Turn &turn) -> PICTURE::Rule {
  if (rule->name != GRADIENT) return rule;
  const double angle = double(told(*rule, "angle") * ::DEGREE);
  const double w = std::hypot(turn.a, turn.b), h = std::hypot(turn.c, turn.d);
  const PATH::Turn still{turn.a / w, turn.b / w, turn.c / h, turn.d / h};
  const auto [x, y] = PATH::turned(
    PATH::Point{std::cos(angle), -std::sin(angle)}, still);
  const Float now = Float(std::atan2(-y, x)) / ::DEGREE;
  const Float off = std::remainder(now - told(*rule, "angle"), 2.0f * ::HALF);
  if (std::fabs(off) < 0.01f) return rule;
  const SHEET::Sheet &sheet = row(GRADIENT)->sheet;
  SHEET::Values values = rule->values;
  const Whole at = SHEET::find(sheet, "angle");
  values[SHEET::place(sheet, at, 0, values)] = std::round(now);
  return made(GRADIENT, std::move(values), rule->words);
}
