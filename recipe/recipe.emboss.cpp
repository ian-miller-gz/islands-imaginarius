// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.emboss.hpp"

#include <cmath>
#include <numbers>

namespace {
using namespace PHOTO;
using RECIPE::Field;

constexpr Float TURN = std::numbers::pi_v<Float> / 180.0f;

auto reach(const PICTURE::Recipe &recipe, const RECIPE::Place &place) -> Float {
  return RECIPE::told(recipe, "height") / Float(Whole{2} << place.level);
}

auto kernel(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  const Float angle = RECIPE::told(recipe, "angle") * ::TURN;
  const Float reach = ::reach(recipe, place);
  const RECIPE::EMBOSS::Slope slope{
    reach * std::cos(angle), -reach * std::sin(angle),
    RECIPE::told(recipe, "amount") / 100.0f};
  return
    [=](const Field &from, Field &to) { RECIPE::EMBOSS::lay(from, slope, to); };
}

auto need(
  const PICTURE::Recipe &recipe, const PICTURE::Window &to,
  const RECIPE::Place &place) -> PICTURE::Window {
  const Integer more = Integer(std::ceil(::reach(recipe, place))) + 1;
  return {
    {to.from.x - more, to.from.y - more}, {to.to.x + more, to.to.y + more}};
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "emboss",
      .title = "emboss.title",
      .fields =
        {{.id = "angle", .least = -180, .most = 180, .resting = 135},
         {.id = "height", .least = 1, .most = 100, .resting = 3},
         {.id = "amount", .least = 1, .most = 500, .resting = 100}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.stylize",
   .rank = 10,
   .kernel = ::kernel,
   .need = ::need});

}  // namespace
