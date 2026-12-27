// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.modify.internal.hpp"

auto PHOTO::TOOLS::MODIFY::smoothed(
  const Cover &cover, Float by, const Share &share) -> Cover {
  const Whole reach = Whole(std::lround(by));
  if (reach == 0) return cover;
  const std::int32_t side = std::int32_t(2 * reach + 1);
  const Window window = widened(cover, Float(reach));
  const auto work = [&](Slab &slab) { boxed(slab, Whole(side), false); };
  Plane plane;
  if (
    !opened(cover, window, 1.0f, share, plane) ||
    !swept(plane, true, reach, work, share) ||
    !swept(plane, false, reach, work, share))
    return cover;
  const std::int32_t less = PALETTE::WHOLE * std::int32_t(reach);
  const auto tone = [&](Integer y, Integer from, Integer to, Channel *row) {
    const std::int32_t *line = plane.cells.data() +
                               Whole(y - window.from.y) * plane.wide +
                               Whole(from - window.from.x);
    for (Integer x = 0; x < to - from; ++x)
      row[x] = Channel(
        std::clamp<std::int32_t>(
          (line[x] + side / 2) / side - less, 0, PALETTE::WHOLE));
  };
  return laid(cover, window, tone, share);
}
