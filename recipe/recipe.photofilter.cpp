// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.pixel.point.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;
using RECIPE::TONE::Three;

struct Glass {
  Three through;

  auto operator()(const Three &one) const -> Three {
    return {
      one.red * through.red, one.green * through.green,
      one.blue * through.blue};
  }
};

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const Float density = RECIPE::READ::part(recipe, "density");
  const Glass glass{RECIPE::PIXEL::scaled(
    RECIPE::READ::colour(recipe, "colour"), density, 1.0f - density)};
  if (!RECIPE::READ::ticked(recipe, "keep"))
    return RECIPE::PIXEL::point(
      [glass](const Three &one) { return RECIPE::PIXEL::held(glass(one)); });
  return RECIPE::PIXEL::point([glass](const Three &one) {
    return RECIPE::PIXEL::relit(glass(one), RECIPE::PIXEL::light(one));
  });
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "photofilter",
      .title = "photofilter.title",
      .fields =
        {{.id = "colour",
          .kind = SHEET::COLOUR,
          .most = 255,
          .resting = Float(0xec8a00)},
         {.id = "density", .least = 1, .most = 100, .resting = 25},
         {.id = "keep", .kind = SHEET::TICK, .most = 1, .resting = 1}}},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 150,
   .point = ::point});

}  // namespace
