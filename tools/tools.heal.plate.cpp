// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.heal.plate.hpp"

#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HEAL;
using PICTURE::Channel;

constexpr Whole WIDE = 2 * REACH + 1;

auto met(const Grid &grid, Channel state) -> Vector<Channel> {
  const Whole wide = grid.wide, count = grid.states.size();
  Vector<Channel> row(count), made(count);
  for (Whole at = REACH; at + REACH < count; ++at)
    for (Whole by = 0; by < WIDE; ++by)
      row[at] |= Channel(grid.states[at + by - REACH] == state);
  for (Whole at = REACH * wide; at + REACH * wide < count; ++at)
    for (Whole by = 0; by < WIDE; ++by)
      made[at] |= row[at + by * wide - REACH * wide];
  return made;
}

auto inner(const Grid &grid, Whole at) -> Flag {
  const Whole x = at % grid.wide, y = at / grid.wide;
  return x >= REACH && y >= REACH && x + REACH < grid.wide &&
         y + REACH < grid.deep;
}

void mixed(const Plate &fine, Plate &made, Whole at, Whole x, Whole y) {
  Float sum[3] = {}, count = 0;
  Channel &state = made.grid.states[at];
  for (const Whole one : under(fine.grid, x, y).at) {
    const Channel own = fine.grid.states[one];
    if (own == OUT || (own == FREE && state == RIM)) continue;
    if (own == RIM && state != FREE) state = RIM;
    if (own == FREE) state = FREE;
    if (own != RIM) continue;
    for (Whole part = 0; part < 3; ++part)
      sum[part] += fine.colours[one * 4 + part];
    count += 1;
  }
  for (Whole part = 0; part < 3 && count > 0; ++part)
    made.colours[at * 4 + part] = sum[part] / count;
}

}  // namespace

auto PHOTO::TOOLS::HEAL::listed(Plate &plate) -> Flag {
  const Grid &grid = plate.grid;
  const Vector<Channel> open = ::met(grid, FREE), bare = ::met(grid, OUT);
  trusted(plate);
  plate.aims.clear();
  plate.sources.assign(grid.states.size(), 0);
  Flag any = false;
  for (Whole at = 0; at < grid.states.size(); ++at) {
    if (!::inner(grid, at)) continue;
    if (open[at] != 0) plate.aims.push_back(at);
    plate.sources[at] = open[at] == 0 && bare[at] == 0;
    any = any || plate.sources[at] != 0;
  }
  return any;
}

auto PHOTO::TOOLS::HEAL::halved(const Plate &plate) -> Plate {
  const Grid &fine = plate.grid;
  Plate made;
  made.grid = {(fine.wide - 1) / 2 + 2, (fine.deep - 1) / 2 + 2, {}};
  made.grid.states.resize(made.grid.wide * made.grid.deep, OUT);
  made.colours.resize(made.grid.states.size() * 4);
  for (Whole y = 1; y + 1 < made.grid.deep; ++y)
    for (Whole x = 1; x + 1 < made.grid.wide; ++x)
      ::mixed(plate, made, y * made.grid.wide + x, x, y);
  return made;
}
