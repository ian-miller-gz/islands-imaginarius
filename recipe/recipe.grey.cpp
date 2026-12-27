// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.parts.hpp"
#include "recipe.pixel.point.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;
using RECIPE::PARTS::Parts, RECIPE::TONE::Three;

struct Grey {
  Parts sliders;

  auto operator()(const Three &one) const -> Float {
    const Parts parts = RECIPE::PARTS::parts(one);
    Float sum = RECIPE::PIXEL::least(one);
    for (Whole range = 0; range < parts.size(); ++range)
      sum += parts[range] * sliders[range];
    return std::clamp(sum, 0.0f, 1.0f);
  }
};

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const auto slider = [&](STRING::Hot field) {
    return RECIPE::READ::part(recipe, field);
  };
  const Grey grey{
    {slider("reds"), slider("yellows"), slider("greens"), slider("cyans"),
     slider("blues"), slider("magentas")}};
  if (!RECIPE::READ::ticked(recipe, "tint"))
    return RECIPE::PIXEL::point([grey](const Three &one) -> Three {
      const Float light = grey(one);
      return {light, light, light};
    });
  const Three colour = RECIPE::READ::colour(recipe, "colour");
  return RECIPE::PIXEL::point(
    [=](const Three &one) { return RECIPE::PIXEL::relit(colour, grey(one)); });
}

auto slider(STRING::Hot id, Float resting) -> SHEET::Field {
  return {.id = id, .least = -200, .most = 300, .resting = resting};
}

const SHEET::Sheet SHEET = {
  .name = "grey",
  .title = "grey.title",
  .fields = {
    ::slider("reds", 40),
    ::slider("yellows", 60),
    ::slider("greens", 40),
    ::slider("cyans", 60),
    ::slider("blues", 20),
    ::slider("magentas", 80),
    {.id = "tint", .kind = SHEET::TICK, .most = 1},
    {.id = "colour",
     .kind = SHEET::COLOUR,
     .most = 255,
     .resting = Float(0xe1d3b3)}}};

const Flag filed = RECIPE::offer(
  {.sheet = ::SHEET,
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 140,
   .point = ::point});

}  // namespace
