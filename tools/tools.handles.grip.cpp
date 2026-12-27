// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.handles.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HANDLES;

constexpr double REACH = 10, EDGE = 5, NARROW = 60;

auto away(Spot one, Spot other) -> double {
  return std::hypot(one.x - other.x, one.y - other.y);
}

auto away(Spot at, Spot from, Spot to) -> double {
  const Spot way{to.x - from.x, to.y - from.y};
  const double square = way.x * way.x + way.y * way.y;
  const double part =
    square > 0 ? ((at.x - from.x) * way.x + (at.y - from.y) * way.y) / square
               : 0;
  const double held = std::clamp(part, 0.0, 1.0);
  return ::away(at, {from.x + way.x * held, from.y + way.y * held});
}

auto inside(const Corners &corners, Spot at) -> Flag {
  Whole left = 0, right = 0;
  for (Whole one = 0; one < 4; ++one) {
    const Spot &from = corners[one], &to = corners[(one + 1) % 4];
    const double side =
      (to.x - from.x) * (at.y - from.y) - (to.y - from.y) * (at.x - from.x);
    left += side < 0;
    right += side > 0;
  }
  return left == 0 || right == 0;
}

auto narrow(const Corners &corners, double unit) -> Flag {
  return std::min(
           ::away(corners[0], corners[1]), ::away(corners[1], corners[2])) <
         ::NARROW * unit;
}

}  // namespace

auto PHOTO::TOOLS::HANDLES::grip(const Box &box, Spot at, double unit) -> Part {
  const Corners &corners = box.corners;
  const Flag within = ::inside(corners, at);
  if (within && ::narrow(corners, unit)) return INSIDE;
  Part nearest = OUTSIDE;
  double least = ::REACH * unit;
  for (Whole corner = 0; corner < 4; ++corner)
    if (const double far = ::away(at, corners[corner]); far <= least) {
      least = far;
      nearest = Part(corner * 2);
    }
  if (nearest != OUTSIDE) return nearest;
  for (Whole side = 0; side < 4; ++side) {
    const Part part = Part(side * 2 + 1);
    if (
      ::away(at, handle(corners, part)) <= ::REACH * unit ||
      ::away(at, corners[side], corners[(side + 1) % 4]) <= ::EDGE * unit)
      return part;
  }
  if (::away(at, box.middle) <= ::REACH * unit) return MIDDLE;
  return within ? INSIDE : OUTSIDE;
}
