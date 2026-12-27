// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "session.export.coding.hpp"

using namespace PHOTO;
using PICTURE::Colour;
using PICTURE::SIDE;

auto PHOTO::SESSION::EXPORT::rows(const Plate &plate, Whole y, Whole count)
  -> Vector<Colour> {
  const PICTURE::Tiles &tiles = plate.picture.layers.front().tiles;
  const Whole wide = tiles.size.w, across = (wide + SIDE - 1) / SIDE;
  Vector<Colour> made(wide * count);
  for (Whole row = 0; row < count; ++row)
    for (Whole x = 0; x < wide; x += SIDE) {
      const PICTURE::Tile &tile =
        PICTURE::at(tiles, (y + row) / SIDE * across + x / SIDE);
      if (!tile) continue;
      const Colour *from = tile->data() + (y + row) % SIDE * SIDE;
      std::copy_n(from, std::min(SIDE, wide - x), &made[row * wide + x]);
    }
  return made;
}

void PHOTO::SESSION::EXPORT::read(Plate &plate) {
  const Whole high = plate.picture.size.h;
  Flag few = true;
  for (Whole y = 0; y < high && (few || !plate.clear); y += SIDE) {
    const Vector<Colour> band = rows(plate, y, std::min(SIDE, high - y));
    PICTURE::Channel least = PALETTE::WHOLE;
    for (const Colour &one : band) least = std::min(least, one.alpha);
    plate.clear = plate.clear || least < PALETTE::WHOLE;
    few = few && PHOTO::EXPORT::counted(plate.colours, band);
  }
  if (!few) plate.colours.clear();
  plate.read = true;
}
