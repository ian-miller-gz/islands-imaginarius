// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.fill.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole LAST = SIDE - 1;

void touched(const Mask &region, Whole tile, const Rows &rows, Vector<Whole> &to) {
  const auto [x, y] = corner(region.size, tile);
  const Integer side = Integer(SIDE);
  const auto add = [&](Flag stands, Integer left, Integer top) {
    const Whole other = seat(region.size, {left, top});
    if (stands && other != NONE) to.push_back(other);
  };
  Row all = 0;
  for (const Row row : rows) all |= row;
  add(true, x, y);
  add((all & 1) != 0, x - side, y);
  add((all >> LAST & 1) != 0, x + side, y);
  add(rows[0] != 0, x, y - side);
  add(rows[LAST] != 0, x, y + side);
}

}  // namespace

auto PHOTO::TOOLS::FILL::reached(const Mask &region) -> Vector<Whole> {
  Vector<Whole> tiles;
  for (const auto &[tile, rows] : region.tiles)
    ::touched(region, tile, rows, tiles);
  std::ranges::sort(tiles);
  const auto spare = std::ranges::unique(tiles);
  tiles.erase(spare.begin(), spare.end());
  return tiles;
}
