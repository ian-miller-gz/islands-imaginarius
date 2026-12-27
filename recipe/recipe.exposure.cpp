// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "recipe.table.hpp"
#include "recipe.tone.hpp"

namespace {
using namespace PHOTO;

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const Float times = std::exp2(RECIPE::told(recipe, "exposure"));
  const Float offset = RECIPE::told(recipe, "offset");
  const Float bend = 1.0f / RECIPE::told(recipe, "gamma");
  return RECIPE::TABLE::point([=](Float value) {
    const Float light = RECIPE::TONE::linear(value) * times + offset;
    const Float bent = std::pow(std::max(light, 0.0f), bend);
    return RECIPE::TONE::encoded(std::min(bent, 1.0f));
  });
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "exposure",
      .title = "exposure.title",
      .fields =
        {{.id = "exposure", .least = -20, .most = 20, .places = 2, .bend = 3},
         {.id = "offset", .least = -0.5f, .most = 0.5f, .places = 4},
         {.id = "gamma",
          .least = 0.01f,
          .most = 9.99f,
          .resting = 1,
          .places = 2,
          .bend = 3}}},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 40,
   .point = ::point});

}  // namespace
