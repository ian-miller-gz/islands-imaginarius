// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.modify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::MODIFY;

constexpr Float LEVEL = 65535.0f / 255.0f;

struct Pair {
  Whole one = 0, other = 0;
  Float share = 0;
};

auto pair(Integer at, Integer from, Whole count, Whole shrink) -> Pair {
  const Float place = (Float(at) + 0.5f) / Float(shrink) - 0.5f - Float(from);
  const Float held = std::clamp(place, 0.0f, Float(count - 1));
  const Whole one = Whole(held);
  return {one, std::min(one + 1, count - 1), held - Float(one)};
}

auto byte(Float level) -> Channel { return Channel(level / ::LEVEL + 0.5f); }

}  // namespace

void PHOTO::TOOLS::MODIFY::enlarged(
  const Plane &plane, Integer y, Integer from, Integer to, Channel *row) {
  const PICTURE::Cell corner = plane.window.from;
  const Pair down = ::pair(y, corner.y, plane.high, plane.shrink);
  const std::int32_t *top = plane.cells.data() + down.one * plane.wide;
  const std::int32_t *foot = plane.cells.data() + down.other * plane.wide;
  if (plane.shrink == 1) {
    for (Integer x = from; x < to; ++x)
      row[x - from] = ::byte(Float(top[x - corner.x]));
    return;
  }
  for (Integer x = from; x < to; ++x) {
    const Pair at = ::pair(x, corner.x, plane.wide, plane.shrink);
    const auto mixed = [&](const std::int32_t *line) {
      return Float(line[at.one]) * (1.0f - at.share) +
             Float(line[at.other]) * at.share;
    };
    row[x - from] =
      ::byte(mixed(top) * (1.0f - down.share) + mixed(foot) * down.share);
  }
}
