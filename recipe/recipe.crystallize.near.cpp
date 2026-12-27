// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <limits>

#include "recipe.crystallize.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Cell;
using RECIPE::Point;
using RECIPE::Spot;
using RECIPE::Squares;

constexpr Float CLEAR = 1.09f;

struct Best {
  const Point *point = nullptr;
  Float square = std::numeric_limits<Float>::max();
};

void sought(
  const Squares &all, Cell square, Integer reach, Spot at, Best &best) {
  const Whole west = Whole(square.x - reach - all.west);
  for (Integer row = square.y - reach; row <= square.y + reach; ++row) {
    const Point *one = &all.points[Whole(row - all.north) * all.wide + west];
    for (Integer left = 2 * reach; left >= 0; --left, ++one) {
      const Float x = one->x - at.x, y = one->y - at.y, far = x * x + y * y;
      if (far < best.square) best = {one, far};
    }
  }
}

}  // namespace

auto PHOTO::RECIPE::nearest(
  const Squares &all, Float cell, Integer x, Integer y) -> Lane {
  const Cell square = {RECIPE::square(x, cell), RECIPE::square(y, cell)};
  const Spot at = {Float(x) + 0.5f, Float(y) + 0.5f};
  Best best;
  ::sought(all, square, 1, at, best);
  if (best.square >= ::CLEAR * ::CLEAR * cell * cell)
    ::sought(all, square, REACH, at, best);
  return best.point->colour;
}
