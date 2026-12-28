// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "recipe.fills.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Colour;
namespace FILLS = RECIPE::FILLS;

constexpr Float FULL = 255.0f;

auto kernel(const PICTURE::Recipe &recipe, const RECIPE::Place &)
  -> RECIPE::Kernel {
  const Colour colour = FILLS::colour(recipe);
  return [colour](const RECIPE::Field &, RECIPE::Field &to) {
    const Float alpha = Float(colour.alpha) / ::FULL;
    const auto lay = [alpha](Vector<Float> &plane, Float value) {
      std::ranges::fill(plane, value / ::FULL * alpha);
    };
    lay(to.red, colour.red);
    lay(to.green, colour.green);
    lay(to.blue, colour.blue);
    lay(to.alpha, ::FULL);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = FILLS::SOLID,
      .title = "fill.solid.title",
      .fields = {{.id = "colour", .kind = SHEET::COLOUR}}},
   .use = RECIPE::MAKE,
   .kernel = ::kernel});

}  // namespace

auto PHOTO::RECIPE::FILLS::solid(Colour colour) -> PICTURE::Rule {
  return made(
    SOLID, {Float(colour.red), Float(colour.green), Float(colour.blue),
            Float(colour.alpha)});
}

auto PHOTO::RECIPE::FILLS::colour(const PICTURE::Recipe &recipe) -> Colour {
  constexpr Whole PARTS = 4;
  if (recipe.values.size() < PARTS) return {};
  const auto part = [&recipe](Whole at) {
    return PICTURE::Channel(std::llround(recipe.values[at]));
  };
  return {part(0), part(1), part(2), part(3)};
}
