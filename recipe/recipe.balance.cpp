// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.pixel.point.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;
using RECIPE::TONE::Three;

constexpr Float END = 0.20f, MIDDLE = 0.60f;

struct Bent {
  Three shadows, middles, highlights;

  static auto moved(Float value, Float low, Float middle, Float high) -> Float {
    const Float rest = 1.0f - value;
    return value + ::END * low * rest * rest +
           ::MIDDLE * middle * value * rest + ::END * high * value * value;
  }

  auto operator()(const Three &one) const -> Three {
    return {
      moved(one.red, shadows.red, middles.red, highlights.red),
      moved(one.green, shadows.green, middles.green, highlights.green),
      moved(one.blue, shadows.blue, middles.blue, highlights.blue)};
  }
};

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const Bent bent{
    RECIPE::READ::three(recipe, 0), RECIPE::READ::three(recipe, 1),
    RECIPE::READ::three(recipe, 2)};
  if (!RECIPE::READ::ticked(recipe, "keep"))
    return RECIPE::PIXEL::point(
      [bent](const Three &one) { return RECIPE::PIXEL::held(bent(one)); });
  return RECIPE::PIXEL::point([bent](const Three &one) {
    return RECIPE::PIXEL::relit(bent(one), RECIPE::PIXEL::light(one));
  });
}

const SHEET::Sheet SHEET = {
  .name = "balance",
  .title = "balance.title",
  .fields = {
    {.id = "tones",
     .kind = SHEET::PAGES,
     .resting = 1,
     .words = {"shadows", "midtones", "highlights"}},
    {.id = "red", .least = -100, .most = 100, .paged = true},
    {.id = "green", .least = -100, .most = 100, .paged = true},
    {.id = "blue", .least = -100, .most = 100, .paged = true},
    {.id = "keep", .kind = SHEET::TICK, .most = 1, .resting = 1}}};

const Flag filed = RECIPE::offer(
  {.sheet = ::SHEET,
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 130,
   .point = ::point});

}  // namespace
