// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "tools.heal.grid.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HEAL;
using PICTURE::Channel;

constexpr Whole SETTLED = 200, SWEEPS = 20;
constexpr Whole NARROW = 24;
constexpr Float EVEN = 1.0f, SLOW = 1.5f, FAST = 1.8f;

void swept(const Grid &grid, Vector<Float> &values, Whole odd, Float over) {
  const Whole wide = grid.wide;
  const Channel *state = grid.states.data();
  Float *value = values.data();
  for (Whole y = 1; y + 1 < grid.deep; ++y)
    for (Whole at = y * wide + 1 + (y + odd) % 2; at + 1 < (y + 1) * wide;
         at += 2) {
      if (state[at] != FREE) continue;
      const Whole count = (state[at - 1] != OUT) + (state[at + 1] != OUT) +
                          (state[at - wide] != OUT) + (state[at + wide] != OUT);
      if (count == 0) continue;
      const Float sum =
        value[at - 1] + value[at + 1] + value[at - wide] + value[at + wide];
      value[at] += over * (sum / Float(count) - value[at]);
    }
}

void settled(const Grid &grid, Vector<Float> &values, Flag last) {
  const Flag narrow = std::max(grid.wide, grid.deep) < ::NARROW;
  const Float over = last ? ::EVEN : narrow ? ::SLOW : ::FAST;
  for (Whole each = 0; each < 2 * (last ? ::SETTLED : ::SWEEPS); ++each)
    ::swept(grid, values, each % 2, over);
}

}  // namespace

void PHOTO::TOOLS::HEAL::solve(
  const Vector<Grid> &grids, Vector<Float> &values) {
  Vector<Vector<Float>> levels = {std::move(values)};
  for (Whole each = 1; each < grids.size(); ++each)
    levels.push_back(risen(grids[each - 1], levels[each - 1], grids[each]));
  ::settled(grids.back(), levels.back(), true);
  for (Whole each = grids.size() - 1; each-- > 0;) {
    const Grid &fine = grids[each], &coarse = grids[each + 1];
    for (Whole y = 1; y + 1 < coarse.deep; ++y)
      for (Whole x = 1; x + 1 < coarse.wide; ++x)
        for (const Whole at : under(fine, x, y).at)
          if (fine.states[at] == FREE)
            levels[each][at] = levels[each + 1][y * coarse.wide + x];
    ::settled(fine, levels[each], false);
  }
  values = std::move(levels.front());
}
