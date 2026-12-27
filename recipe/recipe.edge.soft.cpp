// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.edge.internal.hpp"
#include "recipe.halo.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using EDGE::Plane;
using EDGE::Soft;

auto widened(const Soft &soft) -> Whole {
  return soft.grown > EDGE::LEAST ? Whole(std::ceil(soft.grown)) + 1 : 0;
}

auto blurred(const Soft &soft) -> Whole {
  return Whole(std::ceil(3.0f * soft.sigma)) + 3;
}

auto wide(const Soft &soft) -> Flag { return BLUR::times(soft.sigma) > 0; }

struct Split {
  Integer whole = 0;
  Float part = 0;
};
auto split(Float length) -> Split {
  const Float whole = std::floor(length);
  return {Integer(whole), length - whole};
}

void taken(const Plane &from, Whole rim, Float x, Float y, Plane &to) {
  const Float weights[] = {(1 - x) * (1 - y), x * (1 - y), (1 - x) * y, x * y};
  for (Whole row = 0; row < to.h; ++row) {
    const Float *one = from.cells.data() + (row + rim) * from.w + rim;
    const Float *north = one - from.w;
    Float *made = to.cells.data() + row * to.w;
#pragma GCC ivdep
    for (Integer at = 0; at < Integer(to.w); ++at)
      made[at] = weights[0] * one[at] + weights[1] * one[at - 1] +
                 weights[2] * north[at] + weights[3] * north[at - 1];
  }
}

}  // namespace

auto PHOTO::RECIPE::EDGE::reach(const Soft &soft) -> Whole {
  const Float moved = std::max(std::abs(soft.x), std::abs(soft.y));
  const Whole still =
    ::wide(soft) ? EDGE::WIDE::reach(soft) : ::widened(soft) + ::blurred(soft);
  return still + Whole(std::ceil(moved)) + 1;
}

auto PHOTO::RECIPE::EDGE::soft(
  const Shape &shape, const PICTURE::Window &window, const Soft &soft)
  -> Plane {
  if (::wide(soft)) return EDGE::WIDE::soft(shape, window, soft);
  const Whole grow = ::widened(soft), rim = ::blurred(soft);
  const auto [x, east] = ::split(soft.x);
  const auto [y, south] = ::split(soft.y);
  PICTURE::Window read = RECIPE::grown(window, grow + rim);
  read = {{read.from.x - x, read.from.y - y}, {read.to.x - x, read.to.y - y}};
  const Whole w = Whole(window.to.x - window.from.x);
  const Whole h = Whole(window.to.y - window.from.y);
  const std::optional<Float> all = even(shape, read);
  Plane made{w, h, Vector<Float>(w * h, all.value_or(0.0f))};
  if (all) return made;
  Plane plane = cut(shape, read);
  if (grow > 0) plane = EDGE::grown(plane, soft.grown, grow);
  BLUR::gaussian(plane, soft.sigma);
  ::taken(plane, rim, east, south, made);
  return made;
}
