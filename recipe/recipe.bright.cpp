// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.table.hpp"
#include "recipe.tone.hpp"

namespace {
using namespace PHOTO;

constexpr Float SPAN = 600.0f, PART = 100.0f;

auto contrasted(Float value, Float part) -> Float {
  const Float twice = 2.0f * value;
  if (value < 0.5f) return RECIPE::TONE::bias(twice, part) / 2.0f;
  return 1.0f - RECIPE::TONE::bias(2.0f - twice, part) / 2.0f;
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const Float middle = 0.5f + RECIPE::told(recipe, "brightness") / ::SPAN;
  const Float contrast = RECIPE::told(recipe, "contrast") / ::PART;
  const Float slope = 1.0f + (contrast > 0.0f ? 2.0f : 1.0f) * contrast;
  const Float part = 1.0f / (1.0f + slope);
  return RECIPE::TABLE::point([=](Float value) {
    return ::contrasted(RECIPE::TONE::bias(value, middle), part);
  });
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "bright",
      .title = "bright.title",
      .fields =
        {{.id = "brightness", .least = -150, .most = 150},
         {.id = "contrast", .least = -50, .most = 100}}},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 10,
   .point = ::point});

}  // namespace
