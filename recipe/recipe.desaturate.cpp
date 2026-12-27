// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.hpp"

namespace {
using namespace PHOTO;

auto more(Float one, Float other) -> Float { return one > other ? one : other; }
auto less(Float one, Float other) -> Float { return one < other ? one : other; }

void greyed(PICTURE::Strip &strip) {
  for (Whole one = 0; one < PICTURE::SIDE * 4; ++one) {
    const Float red = strip.red[one], green = strip.green[one],
                blue = strip.blue[one];
    const Float most = ::more(::more(red, green), blue);
    const Float least = ::less(::less(red, green), blue);
    strip.red[one] = strip.green[one] = strip.blue[one] = (most + least) / 2.0f;
  }
}

auto point(const PICTURE::Recipe &) -> PICTURE::Point { return ::greyed; }

const Flag filed = RECIPE::offer(
  {.sheet = {.name = "desaturate", .title = "desaturate.title", .fields = {}},
   .use = RECIPE::ADJUST,
   .menu = "image.adjust",
   .rank = 410,
   .point = ::point});

}  // namespace
