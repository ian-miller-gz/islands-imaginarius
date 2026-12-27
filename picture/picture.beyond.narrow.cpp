// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "picture.beyond.internal.hpp"
#include "picture.frame.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto outer(const Tile &tile, Rows inside) -> Tile {
  constexpr Colour opaque{0, 0, 0, PALETTE::WHOLE};
  return tile ? lay(tile, inside, opaque, true) : tile;
}

auto covered(Size size, Cell cell) -> Rows {
  const Whole tile = seat(size, cell);
  return tile == NONE ? Rows{} : inside(size, tile);
}

}  // namespace

auto PHOTO::PICTURE::BEYOND::narrow(Layer wide, const Window &window, Size size)
  -> Layer {
  if (wide.tiles.size == size) return wide;
  Beyond beyond{window.from, wide.tiles, std::move(wide.mask)};
  const Cell back{-window.from.x, -window.from.y};
  Vector<Patch> inner, outer;
  for (Whole tile = 0; wide.tiles.table && tile < tiles(size); ++tile)
    inner.push_back(
      {tile, PICTURE::cut(
               regathered(wide.tiles, back, across(size), tile), size, tile)});
  for (const Whole tile : met(
         wide.tiles.size,
         {back, {back.x + Integer(size.w), back.y + Integer(size.h)}})) {
    const Cell lies = corner(wide.tiles.size, tile);
    const Rows held =
      ::covered(size, {lies.x + window.from.x, lies.y + window.from.y});
    outer.push_back({tile, ::outer(at(wide.tiles, tile), held)});
  }
  wide.tiles = with({size, nullptr}, inner);
  beyond.tiles = with(beyond.tiles, outer);
  if (beyond.mask)
    wide.mask = std::make_shared<const Cover>(
      shifted(*beyond.mask, window.from.x, window.from.y, size));
  if (beyond.tiles.table || veiled(beyond, size))
    wide.beyond = std::make_shared<const Beyond>(std::move(beyond));
  return wide;
}
