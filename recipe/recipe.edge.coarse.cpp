// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.edge.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using RECIPE::EDGE::Plane;
using RECIPE::EDGE::Shape;

constexpr Integer STEP = Integer(SIDE);

struct Sums {
  Plane &plane;
  Cell from;
  Whole times = 0;

  auto at(Integer x, Integer y) const -> Float * {
    return plane.cells.data() + Whole((y >> times) - from.y) * plane.w +
           Whole((x >> times) - from.x);
  }
};

void row(const Channel *from, Integer count, Integer side, Float *to) {
  for (Integer at = 0; at < count; at += side, ++to) {
    unsigned sum = 0;
    const Integer end = std::min(at + side, count);
    for (Integer x = at; x < end; ++x) sum += from[x];
    *to += Float(sum);
  }
}

void tiled(const Shape &shape, const Window &part, Cell corner, Sums &to) {
  const Whole tile = seat(shape.size, corner);
  const Shade held = shape.at(tile);
  if (!held) return;
  const Integer west = std::max(corner.x, part.from.x);
  const Integer east = std::min(corner.x + ::STEP, part.to.x);
  const Integer north = std::max(corner.y, part.from.y);
  const Integer south = std::min(corner.y + ::STEP, part.to.y);
  for (Integer y = north; y < south; ++y)
    ::row(
      held->data() + Whole((y - corner.y) * ::STEP + west - corner.x),
      east - west, Integer{1} << to.times, to.at(west, y));
}

}  // namespace

auto PHOTO::RECIPE::EDGE::coarse(
  const Shape &shape, const Window &window, Whole times) -> Plane {
  const Window part = held(
    {{window.from.x << times, window.from.y << times},
     {window.to.x << times, window.to.y << times}},
    shape.size);
  Plane made{
    Whole(window.to.x - window.from.x), Whole(window.to.y - window.from.y), {}};
  made.cells.assign(made.w * made.h, 0.0f);
  ::Sums sums{made, window.from, times};
  for (Integer y = part.from.y / ::STEP * ::STEP; y < part.to.y; y += ::STEP)
    for (Integer x = part.from.x / ::STEP * ::STEP; x < part.to.x; x += ::STEP)
      ::tiled(shape, part, {x, y}, sums);
  const Float whole = Float(Whole{1} << (2 * times)) * Float(PALETTE::WHOLE);
  const Float first = shape.turned ? 1.0f : 0.0f;
  const Float by = shape.turned ? -1.0f / whole : 1.0f / whole;
  for (Float &one : made.cells) one = first + by * one;
  return made;
}
