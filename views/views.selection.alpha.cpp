// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "views.selection.alpha.hpp"

#include <algorithm>

namespace {
using namespace PHOTO;

auto shaded(const PICTURE::Tile &tile) -> PICTURE::Shade {
  if (!tile) return nullptr;
  PICTURE::Cells cells;
  std::ranges::transform(*tile, cells.begin(), &PICTURE::Colour::alpha);
  return PICTURE::shade(cells);
}

}  // namespace

auto PHOTO::VIEWS::SELECTION::alpha(
  const PICTURE::Tiles &tiles, const WORK::Share &share) -> PICTURE::Cover {
  const PICTURE::Cover none{tiles.size};
  if (!tiles.table) return none;
  const Whole all = PICTURE::tiles(tiles.size);
  const Whole across = PICTURE::across(tiles.size);
  Vector<PICTURE::Dab> dabs(all);
  const auto row = [&](Whole part) {
    for (Whole at = part * across; at < (part + 1) * across; ++at)
      dabs[at] = {at, ::shaded(PICTURE::at(tiles, at))};
    return true;
  };
  return share(all / across, row) ? PICTURE::with(none, dabs) : none;
}

auto PHOTO::VIEWS::SELECTION::faint(const PICTURE::Cover &cover) -> Flag {
  Flag some = false;
  for (Whole tile = 0; tile < PICTURE::tiles(cover.size); ++tile) {
    if (!PICTURE::shade(cover, tile)) continue;
    const PICTURE::Rows rows = PICTURE::rows(cover, tile);
    if (std::ranges::any_of(rows, [](PICTURE::Row row) { return row != 0; }))
      return false;
    some = true;
  }
  return some;
}

auto PHOTO::VIEWS::SELECTION::standing(const PICTURE::Picture &picture)
  -> PICTURE::Cover {
  if (picture.selection) return *picture.selection;
  const Flag quick = picture.face == PICTURE::QUICK;
  return {picture.size, quick ? PALETTE::WHOLE : PALETTE::Channel{0}, nullptr};
}
