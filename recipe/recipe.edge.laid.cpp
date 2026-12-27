// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>

#include "recipe.edge.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using EDGE::Plane;
using EDGE::Soft;

struct Between {
  Integer first = 0;
  Float part = 0;
};

auto between(Integer pixel, Float moved, Float side) -> Between {
  const Float place = (Float(pixel) + 0.5f - moved) / side - 0.5f;
  const Float low = std::floor(place);
  return {Integer(low), place - low};
}

}  // namespace

auto PHOTO::RECIPE::EDGE::WIDE::met(
  const PICTURE::Window &window, const Soft &soft, Float side)
  -> PICTURE::Window {
  return {
    {::between(window.from.x, soft.x, side).first,
     ::between(window.from.y, soft.y, side).first},
    {::between(window.to.x - 1, soft.x, side).first + 2,
     ::between(window.to.y - 1, soft.y, side).first + 2}};
}

void PHOTO::RECIPE::EDGE::WIDE::laid(
  const Plane &squares, PICTURE::Cell from, const PICTURE::Window &window,
  const Soft &soft, Float side, Plane &to) {
  Vector<Between> across(to.w);
  for (Whole x = 0; x < to.w; ++x)
    across[x] = ::between(window.from.x + Integer(x), soft.x, side);
  Vector<Float> mixed(squares.w);
  for (Whole y = 0; y < to.h; ++y) {
    const auto [first, part] =
      ::between(window.from.y + Integer(y), soft.y, side);
    const Float *north =
      squares.cells.data() + Whole(first - from.y) * squares.w;
    const Float *south = north + squares.w;
    for (Whole x = 0; x < squares.w; ++x)
      mixed[x] = north[x] + (south[x] - north[x]) * part;
    for (Whole x = 0; x < to.w; ++x) {
      const Float *at = mixed.data() + (across[x].first - from.x);
      to.cells[y * to.w + x] = at[0] + (at[1] - at[0]) * across[x].part;
    }
  }
}
