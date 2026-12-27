// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.quick.internal.hpp"

using namespace PHOTO;
using PICTURE::Colour;

auto PHOTO::TOOLS::QUICK::read(
  Field &field, const Reader &reader, PICTURE::Size size,
  const WORK::Share &share) -> Flag {
  field.colours.assign(field.wide * field.high, Colour{});
  const Vector<Whole> tiles = PICTURE::met(size, field.window);
  return share(tiles.size(), [&](Whole part) {
    const PICTURE::Tile tile = reader(tiles[part]);
    if (!tile) return true;
    const auto &[from, to] = field.window;
    const PICTURE::Cell at = PICTURE::corner(size, tiles[part]);
    const Integer side = Integer(PICTURE::SIDE);
    for (Integer y = std::max(at.y, from.y); y < std::min(at.y + side, to.y);
         ++y)
      for (Integer x = std::max(at.x, from.x); x < std::min(at.x + side, to.x);
           ++x)
        field.colours[Whole(y - from.y) * field.wide + Whole(x - from.x)] =
          (*tile)[Whole((y - at.y) * side + x - at.x)];
    return true;
  });
}
