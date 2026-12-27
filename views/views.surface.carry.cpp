// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cstring>
#include <span>

#include <island/graphics/backend/resources.hpp>

#include "../work.hpp"
#include "views.surface.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::VIEWS;
using SURFACE::Screen;
using Line = std::span<const Whole>;

struct Box {
  Whole across = 0, down = 0;
};

auto room(Size size, Whole tile) -> Size {
  const Cell at = corner(size, tile);
  return {
    std::min(SIDE, size.w - Whole(at.x)), std::min(SIDE, size.h - Whole(at.y))};
}

auto boxed(Size size, Line tiles) -> Box {
  const Whole wide = across(size);
  Whole count = 1;
  while (count < tiles.size() && tiles[count] == tiles[0] + count &&
         tiles[count] % wide != 0)
    ++count;
  Whole down = 1;
  const auto under = [&](Whole each) {
    const Whole at = down * count + each;
    return at < tiles.size() && tiles[at] == tiles[each] + down * wide;
  };
  while (under(0) && under(count - 1)) ++down;
  return {count, down};
}

void copied(const Tile &tile, Size room, Colour *to, Whole across) {
  if (!tile) return;
  for (Whole y = 0; y < room.h; ++y)
    std::memcpy(
      to + y * across, tile->data() + y * SIDE, room.w * sizeof(Colour));
}

void written(const Screen &screen, Line tiles, const Box &block) {
  const Cell from = corner(screen.size, tiles.front());
  const Cell end = corner(screen.size, tiles.back());
  const auto [wide, high] = ::room(screen.size, tiles.back());
  const Whole across = Whole(end.x - from.x) + wide;
  const Whole down = Whole(end.y - from.y) + high;
  Vector<Colour> rows(across * down);
  WORK::CREW::run(block.down, [&](Whole y) {
    for (Whole x = 0; x < block.across; ++x) {
      const Whole tile = tiles[y * block.across + x];
      ::copied(
        screen.held.at(tile).laid, ::room(screen.size, tile),
        &rows[y * SIDE * across + x * SIDE], across);
    }
  });
  GFX::TEXTURES::write(
    screen.texture, rows.data(), Whole(from.x), Whole(from.y), across, down);
}

}  // namespace

void PHOTO::VIEWS::SURFACE::carry(Screen &screen, const Vector<Whole> &tiles) {
  if (tiles.empty() || screen.texture == GFX::NONE) return;
  for (Line rest = tiles; !rest.empty();) {
    const Box block = ::boxed(screen.size, rest);
    const Whole count = block.across * block.down;
    ::written(screen, rest.first(count), block);
    rest = rest.subspan(count);
  }
  for (const Whole tile : tiles) {
    screen.tiles[tile].written = screen.version;
    screen.held.erase(tile);
  }
  count(0, tiles.size());
}
