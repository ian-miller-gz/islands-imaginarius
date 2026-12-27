// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "psd.write.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

struct Found {
  Size size;
  Vector<Whole> tiles;
};

auto rim(const Found &found) -> Vector<Whole> {
  const Whole wide = across(found.size);
  Whole west = NONE, east = 0, north = NONE, south = 0;
  for (const Whole tile : found.tiles) {
    west = std::min(west, tile % wide), east = std::max(east, tile % wide);
    north = std::min(north, tile / wide), south = std::max(south, tile / wide);
  }
  Vector<Whole> made;
  for (const Whole tile : found.tiles)
    if (
      tile % wide == west || tile % wide == east || tile / wide == north ||
      tile / wide == south)
      made.push_back(tile);
  return made;
}

template <typename Drawn>
auto boxed(const Found &found, const Drawn &drawn) -> Window {
  Mask mask{found.size, {}};
  for (const Whole tile : ::rim(found)) put(mask, tile, drawn(tile));
  return mask.tiles.empty() ? Window{} : box(mask);
}

auto apart(const Cover &cover, Whole tile) -> Rows {
  const Shade held = shade(cover, tile);
  const Rows room = inside(cover.size, tile);
  Rows rows{};
  for (Whole at = 0; at < SIDE * SIDE; ++at)
    if ((held ? (*held)[at] : 0) != cover.rest)
      rows[at / SIDE] |= Row{1} << at % SIDE;
  for (Whole y = 0; y < SIDE; ++y) rows[y] &= room[y];
  return rows;
}

}  // namespace

auto PHOTO::PSD::box(const Tiles &tiles) -> Window {
  Found found{tiles.size, {}};
  for (Whole tile = 0; tiles.table && tile < tiles.table->size(); ++tile)
    if (at(tiles, tile)) found.tiles.push_back(tile);
  return ::boxed(found, [&](Whole tile) { return drawn(at(tiles, tile)); });
}

auto PHOTO::PSD::veiled(const Cover &cover) -> Window {
  Found found{cover.size, {}};
  for (Whole tile = 0; cover.table && tile < cover.table->size(); ++tile)
    if ((*cover.table)[tile]) found.tiles.push_back(tile);
  return ::boxed(found, [&](Whole tile) { return ::apart(cover, tile); });
}
