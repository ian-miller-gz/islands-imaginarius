// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <memory>

#include "picture.beyond.internal.hpp"
#include "picture.cover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Integer STEP = SIDE;

}  // namespace

auto PHOTO::PICTURE::BEYOND::veiled(const Beyond &beyond, Size size) -> Flag {
  if (!beyond.mask || !beyond.mask->table) return false;
  const Cover &mask = *beyond.mask;
  const Cover clear{{SIDE, SIDE}, mask.rest, nullptr};
  for (Whole tile = 0; tile < tiles(mask.size); ++tile) {
    const Cell at = corner(mask.size, tile);
    const Cell cell{at.x + beyond.from.x, at.y + beyond.from.y};
    const Lies lies = BEYOND::lies(size, cell);
    if (lies == WITHIN || shade(mask, tile) == shade(clear, 0)) continue;
    if (lies == OUTSIDE) return true;
    const Shade rest = BEYOND::each(cell, [&](Cell one) {
      if (seat(size, one) != NONE) return mask.rest;
      return coverage(mask, {one.x - beyond.from.x, one.y - beyond.from.y});
    });
    if (rest != shade(clear, 0)) return true;
  }
  return false;
}

auto PHOTO::PICTURE::BEYOND::known(const Layer &layer) -> Cover {
  const Cover &mask = *layer.mask;
  if (!layer.beyond || !layer.beyond->mask) return mask;
  const auto &[from, tiles, outer] = *layer.beyond;
  return covered(outer->size, mask.rest, [&](Whole tile) {
    const Cell at = corner(outer->size, tile);
    const Cell cell{at.x + from.x, at.y + from.y};
    const Lies lies = BEYOND::lies(mask.size, cell);
    if (lies == OUTSIDE) return shade(*outer, tile);
    if (lies == WITHIN) return regathered(mask, cell, 1, 0);
    return BEYOND::each(cell, [&](Cell one) {
      if (seat(mask.size, one) != NONE) return coverage(mask, one);
      return coverage(*outer, {one.x - from.x, one.y - from.y});
    });
  });
}

auto PHOTO::PICTURE::BEYOND::lies(Size size, Cell cell) -> Lies {
  const Integer w = Integer(size.w), h = Integer(size.h);
  if (cell.x >= w || cell.y >= h) return OUTSIDE;
  if (cell.x <= -::STEP || cell.y <= -::STEP) return OUTSIDE;
  const Flag held =
    cell.x >= 0 && cell.y >= 0 && cell.x + ::STEP <= w && cell.y + ::STEP <= h;
  return held ? WITHIN : ACROSS;
}
