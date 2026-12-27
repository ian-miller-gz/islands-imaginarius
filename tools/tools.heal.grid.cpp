// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "tools.heal.grid.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HEAL;
using PICTURE::Channel;

constexpr Whole SMALL = 10;

auto half(const Grid &fine) -> Grid {
  Grid made{(fine.wide - 1) / 2 + 2, (fine.deep - 1) / 2 + 2, {}};
  made.states.resize(made.wide * made.deep, OUT);
  for (Whole y = 1; y + 1 < made.deep; ++y)
    for (Whole x = 1; x + 1 < made.wide; ++x) {
      Channel &state = made.states[y * made.wide + x];
      for (const Whole at : under(fine, x, y).at) {
        const Channel one = fine.states[at];
        if (one == RIM) state = RIM;
        if (one == FREE && state == OUT) state = FREE;
      }
    }
  return made;
}

}  // namespace

auto PHOTO::TOOLS::HEAL::under(const Grid &fine, Whole x, Whole y) -> Under {
  const Whole west = 2 * x - 1, north = 2 * y - 1;
  const Whole east = std::min(west + 1, fine.wide - 1);
  const Whole south = std::min(north + 1, fine.deep - 1);
  return {
    {north * fine.wide + west, north * fine.wide + east,
     south * fine.wide + west, south * fine.wide + east}};
}

auto PHOTO::TOOLS::HEAL::risen(
  const Grid &fine, const Vector<Float> &values, const Grid &grid)
  -> Vector<Float> {
  Vector<Float> made(grid.states.size());
  for (Whole y = 1; y + 1 < grid.deep; ++y)
    for (Whole x = 1; x + 1 < grid.wide; ++x) {
      if (grid.states[y * grid.wide + x] != RIM) continue;
      Float sum = 0, count = 0;
      for (const Whole at : under(fine, x, y).at)
        if (fine.states[at] == RIM) sum += values[at], count += 1.0f;
      made[y * grid.wide + x] = sum / count;
    }
  return made;
}

auto PHOTO::TOOLS::HEAL::halved(Grid grid) -> Vector<Grid> {
  Vector<Grid> grids = {std::move(grid)};
  while (std::max(grids.back().wide, grids.back().deep) > ::SMALL)
    grids.push_back(::half(grids.back()));
  return grids;
}
