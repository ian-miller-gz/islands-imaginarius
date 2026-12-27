// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.turned.hpp"

#include <iterator>

namespace {
using namespace PHOTO;

struct Turn {
  Flag crossed = false, across = false, down = false;
};

constexpr Turn TURNS[] = {
  {},
  {.across = true},
  {.across = true, .down = true},
  {.down = true},
  {.crossed = true},
  {.crossed = true, .down = true},
  {.crossed = true, .across = true, .down = true},
  {.crossed = true, .across = true}};

}  // namespace

auto PHOTO::CONVERT::way(PICTURE::Size stored, Whole turn) -> Way {
  const Flag known = turn >= 1 && turn <= std::size(::TURNS);
  const auto [crossed, across, down] = ::TURNS[known ? turn - 1 : 0];
  const Integer w = Integer(stored.w), h = Integer(stored.h);
  const Integer column = across ? -1 : 1, row = down ? -w : w;
  return {
    crossed ? PICTURE::Size{stored.h, stored.w} : stored,
    (across ? w - 1 : 0) + (down ? (h - 1) * w : 0), crossed ? row : column,
    crossed ? column : row};
}

auto PHOTO::CONVERT::turned(Raster raster, Whole turn) -> Raster {
  if (turn <= 1 || turn > std::size(::TURNS)) return raster;
  const Way way = CONVERT::way({raster.w, raster.h}, turn);
  Raster seen{way.seen.w, way.seen.h, {}};
  seen.pixels.reserve(raster.pixels.size());
  for (Whole y = 0; y < seen.h; ++y)
    for (Whole x = 0; x < seen.w; ++x)
      seen.pixels.push_back(raster.pixels[Whole(
        way.from + Integer(y) * way.down + Integer(x) * way.right)]);
  return seen;
}
