// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.modify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::MODIFY;
using PICTURE::SIDE;

auto toned(const Window &part, const Tone &tone) -> PICTURE::Shade {
  PICTURE::Cells cells{};
  for (Integer y = part.from.y; y < part.to.y; ++y) {
    const Whole at = Whole(y) % SIDE * SIDE + Whole(part.from.x) % SIDE;
    tone(y, part.from.x, part.to.x, cells.data() + at);
  }
  return PICTURE::shade(cells);
}

}  // namespace

auto PHOTO::TOOLS::MODIFY::laid(
  const Cover &cover, const Window &window, const Tone &tone,
  const Share &share) -> Cover {
  Vector<PICTURE::Dab> dabs(PICTURE::tiles(cover.size));
  const auto part = [&](Whole tile) {
    const PICTURE::Cell corner = PICTURE::corner(cover.size, tile);
    const Integer side = Integer(SIDE);
    const Window met = {
      {std::max(corner.x, window.from.x), std::max(corner.y, window.from.y)},
      {std::min(corner.x + side, window.to.x),
       std::min(corner.y + side, window.to.y)}};
    dabs[tile].tile = tile;
    if (met.from.x < met.to.x && met.from.y < met.to.y)
      dabs[tile].laid = ::toned(met, tone);
    return true;
  };
  if (!share(dabs.size(), part)) return cover;
  return PICTURE::with(Cover{cover.size, cover.rest, nullptr}, dabs);
}
