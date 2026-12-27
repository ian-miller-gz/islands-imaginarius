// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <bit>
#include <utility>

#include "../cartridge.hpp"
#include "picture.cover.internal.hpp"
#include "picture.tiles.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole FULL = PALETTE::WHOLE;

auto parted(const Pixels &colours, const Cells &by) -> Tile {
  auto made = std::make_shared<Pixels>(colours);
  for (Whole at = 0; at < made->size(); ++at) {
    Colour &colour = (*made)[at];
    colour.alpha =
      Channel((Whole(colour.alpha) * by[at] + ::FULL / 2) / ::FULL);
  }
  return shared(std::move(made));
}

}  // namespace

auto PHOTO::PICTURE::selection(Cover cover) -> Selection {
  if (cover.rest == 0 && !cover.table) return nullptr;
  return std::make_shared<const Cover>(std::move(cover));
}

auto PHOTO::PICTURE::selection(const Mask &mask) -> Selection {
  return selection(cover(mask));
}

auto PHOTO::PICTURE::rows(const Cover &cover, Whole tile, Channel least)
  -> Rows {
  const Shade held = shade(cover, tile);
  if (!held && least > 0) return {};
  Rows made = inside(cover.size, tile);
  if (held == whole()) return made;
  const Cells &all = cells(held);
  for (Whole y = 0; y < SIDE; ++y) {
    Row row = 0;
    for (Whole x = 0; x < SIDE; ++x)
      row |= Row(all[y * SIDE + x] >= least) << x;
    made[y] &= row;
  }
  return made;
}

auto PHOTO::PICTURE::chosen(const Cover &cover, Cell cell) -> Flag {
  return seat(cover.size, cell) != NONE && coverage(cover, cell) >= 128;
}

auto PHOTO::PICTURE::count(const Cover &cover) -> Whole {
  Whole count = 0;
  for (Whole tile = 0; tile < tiles(cover.size); ++tile)
    for (const Row row : rows(cover, tile)) count += Whole(std::popcount(row));
  return count;
}

auto PHOTO::PICTURE::lay(
  const Tile &under, const Shade &by, const Tile &colours, Flag erase) -> Tile {
  if (!by || !colours) return under;
  const Tile top = by == whole() ? colours : ::parted(*colours, *by);
  return lay(under, PICTURE::FULL, top, erase);
}
