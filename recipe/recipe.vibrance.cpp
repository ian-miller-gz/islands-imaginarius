// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.pixel.point.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;
using RECIPE::PIXEL::Seen, RECIPE::TONE::Three;

constexpr Float SKIN = 25.0f;

auto gentle(Float sixth) -> Float {
  const Float away = std::fabs(sixth * 60.0f - ::SKIN);
  const Float near = std::min(away, 360.0f - away);
  return 1.0f - 0.5f * std::max(0.0f, 1.0f - near / ::SKIN);
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const Float vibrance = RECIPE::READ::part(recipe, "vibrance");
  const Float all = 1.0f + RECIPE::READ::part(recipe, "saturation");
  const Float muted = std::max(vibrance, 0.0f);
  const Float even = all * (1.0f + 0.7f * std::min(vibrance, 0.0f));
  return RECIPE::PIXEL::point([=](const Three &one) {
    const Seen seen = RECIPE::PIXEL::seen(one);
    const Float strong = seen.chroma / std::max(seen.most, 1e-6f);
    const Float more = muted * (1.0f - strong) * ::gentle(seen.sixth);
    const Float part = even * (1.0f + more), light = RECIPE::PIXEL::light(one);
    return RECIPE::PIXEL::clipped(
      RECIPE::PIXEL::scaled(one, part, light - light * part), light);
  });
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "vibrance",
      .title = "vibrance.title",
      .fields =
        {{.id = "vibrance", .least = -100, .most = 100},
         {.id = "saturation", .least = -100, .most = 100}}},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 110,
   .point = ::point});

}  // namespace
