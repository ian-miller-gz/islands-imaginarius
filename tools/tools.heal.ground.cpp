// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "tools.heal.internal.hpp"

using namespace PHOTO::PICTURE;

auto PHOTO::TOOLS::HEAL::ground(SEARCH::Reader reader, Size size) -> Ground {
  const Whole count = PICTURE::tiles(size);
  return {std::move(reader), size, Vector<Tile>(count), Vector<Channel>(count)};
}

auto PHOTO::TOOLS::HEAL::read(
  Ground &ground, Vector<Whole> tiles, const WORK::Share &share) -> Flag {
  std::ranges::sort(tiles);
  const auto twice = std::ranges::unique(tiles);
  tiles.erase(twice.begin(), twice.end());
  std::erase_if(tiles, [&](Whole tile) { return ground.read[tile] != 0; });
  return tiles.empty() || share(tiles.size(), [&](Whole part) {
           ground.tiles[tiles[part]] = ground.reader(tiles[part]);
           ground.read[tiles[part]] = 1;
           return true;
         });
}

auto PHOTO::TOOLS::HEAL::colour(const Ground &ground, Cell cell) -> Colour {
  if (
    cell.x < 0 || cell.y < 0 || cell.x >= Integer(ground.size.w) ||
    cell.y >= Integer(ground.size.h))
    return {};
  const Whole across = (ground.size.w + SIDE - 1) / SIDE;
  const Whole x = Whole(cell.x), y = Whole(cell.y);
  const Tile &held = ground.tiles[y / SIDE * across + x / SIDE];
  return held ? (*held)[y % SIDE * SIDE + x % SIDE] : Colour{};
}
