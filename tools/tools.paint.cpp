// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.paint.hpp"

using namespace PHOTO::PICTURE;

auto PHOTO::TOOLS::plain(Colour colour) -> Source {
  return [made = tile(colour)](Whole, const Tile &) { return made; };
}

auto PHOTO::TOOLS::painted(
  const Picture &before, const Paint &paint, Whole tile, const Shade &cover)
  -> Tile {
  const Shade by = thinned(paint, cover, corner(before.size, tile));
  if (!by) return target(before, tile);
  return mixed(before, tile, full(before, paint, tile), by);
}
