// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>
#include <cstdint>

#include "recipe.hpp"

namespace {
using namespace PHOTO;

constexpr Float RED = 0.30f * 255.0f, GREEN = 0.59f * 255.0f,
                BLUE = 0.11f * 255.0f;

void parted(PICTURE::Strip &strip, std::int32_t level) {
  for (Whole one = 0; one < PICTURE::SIDE * 4; ++one) {
    const Float light = ::RED * strip.red[one] + ::GREEN * strip.green[one] +
                        ::BLUE * strip.blue[one];
    const Float made = std::int32_t(light + 0.5f) >= level ? 1.0f : 0.0f;
    strip.red[one] = strip.green[one] = strip.blue[one] = made;
  }
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const auto level = std::int32_t(std::round(RECIPE::told(recipe, "level")));
  return [level](PICTURE::Strip &strip) { ::parted(strip, level); };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "threshold",
      .title = "threshold.title",
      .fields =
        {{.id = "histogram", .kind = SHEET::BOARD, .deep = 88},
         {.id = "level", .least = 1, .most = 255, .resting = 128}}},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 230,
   .point = ::point});

}  // namespace
