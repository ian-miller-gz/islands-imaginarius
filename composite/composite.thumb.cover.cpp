// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstring>

#include "composite.thumb.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole BYTES = sizeof(Colour);

struct Inside {
  Whole west = 0, north = 0, east = 0, south = 0;
};

auto inside(Cell corner, const Window &window) -> Inside {
  const Integer side = SIDE;
  return {
    Whole(std::max<Integer>(window.from.x - corner.x, 0)),
    Whole(std::max<Integer>(window.from.y - corner.y, 0)),
    Whole(std::min(window.to.x - corner.x, side)),
    Whole(std::min(window.to.y - corner.y, side))};
}

auto summed(const Shade &shade, const Inside &part) -> Whole {
  const Whole count = (part.east - part.west) * (part.south - part.north);
  if (!shade) return 0;
  if (shade == whole()) return count * PALETTE::WHOLE;
  Whole sum = 0;
  for (Whole y = part.north; y < part.south; ++y)
    for (Whole x = part.west; x < part.east; ++x) sum += (*shade)[y * SIDE + x];
  return sum;
}

auto mean(const Cover &cover, const Window &window) -> Channel {
  const Whole count =
    Whole(window.to.x - window.from.x) * Whole(window.to.y - window.from.y);
  Whole sum = 0;
  for (const Whole tile : met(cover.size, window))
    sum +=
      ::summed(shade(cover, tile), ::inside(corner(cover.size, tile), window));
  return Channel((sum + count / 2) / count);
}

}  // namespace

void PHOTO::COMPOSITE::THUMB::lay(
  const Cover &cover, const Part &part, Vector<Byte> &cell, Whole side) {
  const Size fit = THUMB::fit(cover.size, side);
  for (Whole y = part.y; y < part.y + part.h; ++y)
    for (Whole x = part.x; x < part.x + part.w; ++x) {
      const Channel grey =
        ::mean(cover, THUMB::covered(cover.size, fit, {x, y, 1, 1}));
      const Colour one{grey, grey, grey, PALETTE::WHOLE};
      std::memcpy(&cell[(y * side + x) * ::BYTES], &one, ::BYTES);
    }
}
