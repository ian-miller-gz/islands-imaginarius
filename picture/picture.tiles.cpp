// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.tiles.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto clear(const Colour &colour) -> Flag { return colour.alpha == 0; }

auto taken(Size size, const Vector<Colour> &colours, Whole tile) -> Tile {
  const Cell at = corner(size, tile);
  const Whole x = Whole(at.x), y = Whole(at.y);
  const Whole wide = std::min(SIDE, size.w - x);
  auto made = std::make_shared<Pixels>();
  for (Whole row = 0; row < std::min(SIDE, size.h - y); ++row)
    std::copy_n(
      colours.begin() + Integer((y + row) * size.w + x), wide,
      made->begin() + Integer(row * SIDE));
  return PICTURE::tile(*made);
}

}  // namespace

auto PHOTO::PICTURE::at(const Tiles &tiles, Whole tile) -> const Tile & {
  static const Tile none;
  if (!tiles.table || tile >= tiles.table->size()) return none;
  return (*tiles.table)[tile];
}

auto PHOTO::PICTURE::colour(const Tiles &tiles, Cell cell) -> Colour {
  const Whole place = seat(tiles.size, cell);
  const Tile &held = at(tiles, place);
  if (place == NONE || !held) return {};
  return (*held)[Whole(cell.y) % SIDE * SIDE + Whole(cell.x) % SIDE];
}

auto PHOTO::PICTURE::with(const Tiles &tiles, const Vector<Patch> &patches)
  -> Tiles {
  Vector<Tile> table =
    tiles.table ? *tiles.table : Vector<Tile>(PICTURE::tiles(tiles.size));
  for (const Patch &patch : patches)
    if (patch.tile < table.size()) table[patch.tile] = patch.laid;
  if (std::ranges::none_of(table, [](const Tile &one) { return Flag(one); }))
    return {tiles.size, nullptr};
  return {tiles.size, std::make_shared<const Vector<Tile>>(std::move(table))};
}

auto PHOTO::PICTURE::shared(std::shared_ptr<Pixels> pixels) -> Tile {
  return std::ranges::all_of(*pixels, ::clear) ? nullptr : std::move(pixels);
}

auto PHOTO::PICTURE::tile(const Pixels &pixels) -> Tile {
  auto made = std::make_shared<Pixels>(pixels);
  std::ranges::replace_if(*made, ::clear, Colour{});
  return shared(std::move(made));
}

auto PHOTO::PICTURE::tile(Colour colour) -> Tile {
  if (::clear(colour)) return nullptr;
  auto made = std::make_shared<Pixels>();
  made->fill(colour);
  return made;
}

auto PHOTO::PICTURE::tiles(Size size, const Vector<Colour> &colours) -> Tiles {
  Vector<Patch> patches;
  if (colours.size() >= size.w * size.h)
    for (Whole tile = 0; tile < tiles(size); ++tile)
      patches.push_back({tile, ::taken(size, colours, tile)});
  return with({size, nullptr}, patches);
}
