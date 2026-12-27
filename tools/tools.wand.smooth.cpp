// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.wand.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole WIDE = SIDE + 2;
constexpr Integer ABOUT = 3;
constexpr Whole NEAR = 9, LEAST = 4, STEEP = 8, HALF = 128;

using Around = std::array<Rows, NEAR>;
using Grid = std::array<Byte, WIDE * WIDE>;

enum Lie { EMPTY, MIXED, WHOLE };

auto gathered(const Mask &mask, Whole tile, Around &around) -> Lie {
  const Cell at = corner(mask.size, tile);
  const Integer side = Integer(SIDE);
  Flag empty = true, whole = true;
  for (Whole n = 0; n < NEAR; ++n) {
    const Integer x = Integer(n) % ABOUT - 1, y = Integer(n) / ABOUT - 1;
    const Whole near = seat(mask.size, {at.x + x * side, at.y + y * side});
    if (near == PHOTO::NONE) continue;
    around[n] = rows(mask, near);
    empty = empty && around[n] == Rows{};
    whole = whole && around[n] == inside(mask.size, near);
  }
  return empty ? EMPTY : whole ? WHOLE : MIXED;
}

auto spread(const Mask &mask, Whole tile, const Around &around) -> Grid {
  const Cell at = corner(mask.size, tile);
  const auto held = [](Integer place, Integer from, Whole all) {
    return Whole(
      std::clamp(place - 1 + from, 0l, Integer(all) - 1) - from +
      Integer(SIDE));
  };
  std::array<Whole, WIDE> across;
  for (Whole x = 0; x < WIDE; ++x)
    across[x] = held(Integer(x), at.x, mask.size.w);
  Grid grid;
  for (Whole y = 0; y < WIDE; ++y) {
    const Whole down = held(Integer(y), at.y, mask.size.h);
    const Rows *line = &around[down / SIDE * Whole(ABOUT)];
    for (Whole x = 0; x < WIDE; ++x)
      grid[y * WIDE + x] =
        line[across[x] / SIDE][down % SIDE] >> across[x] % SIDE & 1;
  }
  return grid;
}

auto level(Whole sum, Flag chosen) -> Channel {
  const Whole over = std::max(sum, LEAST) - LEAST;
  const Whole made = std::min((over * 255 + STEEP / 2) / STEEP, Whole{255});
  return Channel(chosen ? std::max(made, HALF) : std::min(made, HALF - 1));
}

auto softened(const Grid &grid) -> Shade {
  Cells cells;
  Grid lines;
  for (Whole y = 0; y < WIDE; ++y)
    for (Whole x = y * WIDE + 1; x < y * WIDE + 1 + SIDE; ++x)
      lines[x] = Byte(grid[x - 1] + 2 * grid[x] + grid[x + 1]);
  for (Whole y = 0; y < SIDE; ++y)
    for (Whole x = 0; x < SIDE; ++x) {
      const Whole at = (y + 1) * WIDE + x + 1;
      const Whole sum = lines[at - WIDE] + 2 * lines[at] + lines[at + WIDE];
      cells[y * SIDE + x] = ::level(sum, grid[at] != 0);
    }
  return shade(cells);
}

}  // namespace

auto PHOTO::TOOLS::WAND::smoothed(const Mask &mask, const WORK::Share &share)
  -> Cover {
  Vector<Dab> dabs(tiles(mask.size));
  const Flag made = share(dabs.size(), [&](Whole tile) {
    Around around{};
    const Lie lie = ::gathered(mask, tile, around);
    dabs[tile] = {tile, lie == WHOLE ? whole() : nullptr};
    if (lie == MIXED)
      dabs[tile].laid = ::softened(::spread(mask, tile, around));
    return true;
  });
  return with(Cover{mask.size}, made ? dabs : Vector<Dab>{});
}

auto PHOTO::TOOLS::WAND::edged(
  const Mask &mask, const Choice &choice, const WORK::Share &share) -> Cover {
  return choice.smooth ? smoothed(mask, share) : cover(mask);
}
