// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.pixel.point.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;
using RECIPE::TONE::Three;

struct Out {
  Three from;
  Float constant = 0;

  auto operator()(const Three &one) const -> Float {
    const Float sum = from.red * one.red + from.green * one.green +
                      from.blue * one.blue + constant;
    return std::clamp(sum, 0.0f, 1.0f);
  }
};

struct Mixer {
  Out red, green, blue;

  auto operator()(const Three &one) const -> Three {
    return {red(one), green(one), blue(one)};
  }
};

auto out(const PICTURE::Recipe &recipe, Whole page) -> Out {
  return {
    RECIPE::READ::three(recipe, page),
    RECIPE::READ::part(recipe, "constant", page)};
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const Mixer mixer{::out(recipe, 0), ::out(recipe, 1), ::out(recipe, 2)};
  if (!RECIPE::READ::ticked(recipe, "monochrome"))
    return RECIPE::PIXEL::point(mixer);
  return RECIPE::PIXEL::point([mixer](const Three &one) -> Three {
    const Float light = std::min(RECIPE::PIXEL::light(mixer(one)), 1.0f);
    return {light, light, light};
  });
}

auto slider(STRING::Hot id, Vector<Float> rests) -> SHEET::Field {
  return {
    .id = id,
    .least = -200,
    .most = 200,
    .paged = true,
    .rests = std::move(rests)};
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "mixer",
      .title = "mixer.title",
      .fields =
        {{.id = "output",
          .kind = SHEET::PAGES,
          .words = {"red", "green", "blue"}},
         ::slider("red", {100, 0, 0}),
         ::slider("green", {0, 100, 0}),
         ::slider("blue", {0, 0, 100}),
         ::slider("constant", {}),
         {.id = "monochrome", .kind = SHEET::TICK, .most = 1}}},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 160,
   .point = ::point});

}  // namespace
