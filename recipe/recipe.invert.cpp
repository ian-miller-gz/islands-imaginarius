// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.hpp"

namespace {
using namespace PHOTO;

auto point(const PICTURE::Recipe &) -> PICTURE::Point {
  return [](PICTURE::Strip &strip) {
    for (auto *plane : {&strip.red, &strip.green, &strip.blue})
      for (Float &one : *plane) one = 1.0f - one;
  };
}

const Flag filed = RECIPE::offer(
  {.sheet = {.name = "invert", .title = "invert.title"},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 210,
   .point = ::point});

}  // namespace
