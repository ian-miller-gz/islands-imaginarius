// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.liquify.internal.hpp"

namespace {
using namespace PHOTO;

auto keys(Float part) -> std::array<Float, 4> {
  const Float two = part * part, three = two * part;
  return {
    -0.5f * three + two - 0.5f * part, 1.5f * three - 2.5f * two + 1.0f,
    -1.5f * three + 2.0f * two + 0.5f * part, 0.5f * three - 0.5f * two};
}

auto held(Float at, Whole room) -> Float {
  return std::clamp(at, 1.0f, Float(room) - 2.001f);
}

}  // namespace

auto PHOTO::TOOLS::LIQUIFY::taken(const Plane &plane, Float x, Float y)
  -> VIEWPORT::Point {
  x = ::held(x, plane.w);
  y = ::held(y, plane.h);
  const Whole left = Whole(x), top = Whole(y);
  const auto wide = ::keys(x - Float(left)), deep = ::keys(y - Float(top));
  VIEWPORT::Point sum;
  for (Whole row = 0; row < 4; ++row) {
    const Whole from = (top + row - 1) * plane.w + left - 1;
    const Float *one = plane.x.data() + from, *other = plane.y.data() + from;
    sum.x += deep[row] * (one[0] * wide[0] + one[1] * wide[1] +
                          one[2] * wide[2] + one[3] * wide[3]);
    sum.y += deep[row] * (other[0] * wide[0] + other[1] * wide[1] +
                          other[2] * wide[2] + other[3] * wide[3]);
  }
  return sum;
}
