// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.cover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto coloured(const Rows &rows) -> Shade {
  auto made = std::make_shared<Cells>();
  for (Whole at = 0; at < made->size(); ++at)
    (*made)[at] = (rows[at / SIDE] >> at % SIDE & 1) != 0 ? PALETTE::WHOLE : 0;
  return made;
}

auto barred(const Cells &cells, Channel least) -> Rows {
  Rows rows{};
  for (Whole y = 0; y < SIDE; ++y) {
    Row row = 0;
    for (Whole x = 0; x < SIDE; ++x)
      row |= Row(cells[y * SIDE + x] >= least) << x;
    rows[y] = row;
  }
  return rows;
}

auto equal(const Shade &one, const Shade &other, Size inside) -> Flag {
  if (one == other) return true;
  if (!one || !other) return false;
  for (Whole y = 0; y < inside.h; ++y) {
    const Whole row = y * SIDE;
    if (!std::equal(
          one->begin() + row, one->begin() + row + inside.w,
          other->begin() + row))
      return false;
  }
  return true;
}

}  // namespace

auto PHOTO::PICTURE::coverage(const Cover &cover, Cell cell) -> Channel {
  const Whole tile = seat(cover.size, cell);
  if (tile == NONE) return cover.rest;
  const Shade held = shade(cover, tile);
  return cells(held)[Whole(cell.y) % SIDE * SIDE + Whole(cell.x) % SIDE];
}

auto PHOTO::PICTURE::cover(const Mask &mask) -> Cover {
  return covered(mask.size, 0, [&](Whole tile) -> Shade {
    const auto found = mask.tiles.find(tile);
    if (found == mask.tiles.end()) return nullptr;
    if (found->second == FULL) return whole();
    return settled(::coloured(found->second), room(mask.size, tile));
  });
}

auto PHOTO::PICTURE::bits(const Cover &cover, Channel least) -> Mask {
  Mask made{cover.size, {}};
  for (Whole tile = 0; tile < tiles(cover.size); ++tile) {
    const Shade held = shade(cover, tile);
    if (!held && least > 0) continue;
    put(made, tile, held == whole() ? FULL : ::barred(cells(held), least));
  }
  return made;
}

auto PHOTO::PICTURE::box(const Cover &cover) -> Window {
  return box(bits(cover, 1));
}

auto PHOTO::PICTURE::alike(const Cover &one, const Cover &other) -> Flag {
  if (one.size != other.size || one.rest != other.rest) return false;
  if (one.table == other.table) return true;
  for (Whole tile = 0; tile < tiles(one.size); ++tile)
    if (!::equal(shade(one, tile), shade(other, tile), room(one.size, tile)))
      return false;
  return true;
}
