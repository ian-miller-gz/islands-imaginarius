// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.hue.hpp"

#include "recipe.hue.range.hpp"
#include "recipe.pixel.point.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;
using RECIPE::HUE::Shift, RECIPE::PIXEL::Seen, RECIPE::TONE::Three;

constexpr Whole RANGES = 6;
constexpr Float SIXTH = 60.0f, TINTED = 0.25f;

auto shift(const PICTURE::Recipe &recipe, Whole page) -> Shift {
  return {
    RECIPE::told(recipe, "hue", page) / ::SIXTH,
    RECIPE::READ::part(recipe, "saturation", page),
    RECIPE::READ::part(recipe, "lightness", page)};
}

struct Ranged {
  Shift all;
  std::array<Shift, ::RANGES> ranges;

  auto operator()(const Three &one) const -> Three {
    const Seen seen = RECIPE::PIXEL::seen(one);
    const auto weights = RECIPE::RANGE::weights(seen.sixth);
    const Float coloured = std::min(1.0f, 10.0f * seen.chroma);
    Shift sum = all;
    for (Whole range = 0; range < ::RANGES; ++range) {
      const Float weight = weights[range];
      sum.turn += weight * ranges[range].turn;
      sum.saturation += weight * ranges[range].saturation;
      sum.lightness += weight * coloured * ranges[range].lightness;
    }
    sum.saturation = std::clamp(sum.saturation, -1.0f, 1.0f);
    sum.lightness = std::clamp(sum.lightness, -1.0f, 1.0f);
    return RECIPE::HUE::shifted(seen, sum);
  }
};

auto tinted(const Shift &all) -> PICTURE::Point {
  const Float more = all.saturation > 0 ? 1.0f - ::TINTED : ::TINTED;
  const Float saturation = ::TINTED + more * all.saturation;
  const Three hue = RECIPE::PIXEL::turned({1.0f, 2.0f, 0.0f}, all.turn);
  return RECIPE::PIXEL::point([=, lightness = all.lightness](const Three &one) {
    const Float light =
      (RECIPE::PIXEL::most(one) + RECIPE::PIXEL::least(one)) / 2.0f;
    const Float reach = saturation * std::min(light, 1.0f - light);
    return RECIPE::HUE::lit(
      RECIPE::PIXEL::scaled(hue, reach, light), lightness);
  });
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  Ranged ranged{::shift(recipe, 0), {}};
  if (RECIPE::READ::ticked(recipe, "colourize")) return ::tinted(ranged.all);
  Flag resting = true;
  for (Whole range = 0; range < ::RANGES; ++range) {
    const Shift one = ranged.ranges[range] = ::shift(recipe, range + 1);
    resting =
      resting && one.turn == 0 && one.saturation == 0 && one.lightness == 0;
  }
  if (!resting) return RECIPE::PIXEL::point(ranged);
  return RECIPE::PIXEL::point([all = ranged.all](const Three &one) {
    return RECIPE::HUE::shifted(RECIPE::PIXEL::seen(one), all);
  });
}

auto way(STRING::Hot id, Float most, STRING::Hot ground) -> SHEET::Field {
  return {
    .id = id, .least = -most, .most = most, .paged = true, .ground = ground};
}

const SHEET::Sheet SHEET = {
  .name = "hue",
  .title = "hue.title",
  .fields = {
    {.id = "range",
     .kind = SHEET::PAGES,
     .words = {"master", "reds", "yellows", "greens", "cyans", "blues", "magentas"},
     .unless = "colourize"},
    ::way("hue", 180, "colour.shift"),
    ::way("saturation", 100, "colour.strength"),
    ::way("lightness", 100, "colour.light"),
    {.id = "bars", .kind = SHEET::BOARD, .deep = 28},
    {.id = "colourize", .kind = SHEET::TICK, .most = 1}}};

const Flag filed = RECIPE::offer(
  {.sheet = ::SHEET,
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 120,
   .point = ::point});

}  // namespace
