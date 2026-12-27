// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "convert.jpeg.internal.hpp"

void PHOTO::CONVERT::JPEG::stand(
  Cells &cells, const Frame &frame, Whole count) {
  for (Whole each = 0; each < frame.planes.size(); ++each) {
    const Plane &plane = frame.planes[each];
    cells.planes[each].assign(count * plane.down * plane.columns * CELLS, 0);
  }
}

void PHOTO::CONVERT::JPEG::drawn(Frame &frame, Cells &cells, Whole row) {
  for (Whole each = 0; each < frame.planes.size(); ++each) {
    Plane &plane = frame.planes[each];
    const Whole wide = plane.columns * SIDE, count = plane.columns * plane.down;
    std::int16_t *from = &cells.planes[each][row * count * CELLS];
    std::uint8_t *to =
      &plane.pixels[(cells.from + row) * plane.down * SIDE * wide];
    for (Whole at = 0; at < count; ++at)
      waved(
        from + at * CELLS, frame.shares[plane.shares],
        to + at / plane.columns * SIDE * wide + at % plane.columns * SIDE,
        wide);
    std::fill_n(from, count * CELLS, std::int16_t{0});
  }
}
