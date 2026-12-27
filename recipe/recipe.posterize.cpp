// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <cstdint>

#include "recipe.hpp"

namespace {
using namespace PHOTO;

constexpr Float FULL = 255.0f, BYTES = 256.0f;

void stepped(Float *plane, Float count) {
  const Float parts = count / ::BYTES, last = count - 1.0f;
  for (Whole one = 0; one < PICTURE::SIDE * 4; ++one) {
    const auto byte = std::int32_t(plane[one] * ::FULL + 0.5f);
    plane[one] = Float(std::int32_t(Float(byte) * parts)) / last;
  }
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const Float count =
    std::max(std::round(RECIPE::told(recipe, "levels")), 2.0f);
  return [count](PICTURE::Strip &strip) {
    for (auto *plane : {&strip.red, &strip.green, &strip.blue})
      ::stepped(plane->data(), count);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "posterize",
      .title = "posterize.title",
      .fields = {{.id = "levels", .least = 2, .most = 255, .resting = 4}}},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 220,
   .point = ::point});

}  // namespace
