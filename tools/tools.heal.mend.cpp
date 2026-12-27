// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "tools.heal.plate.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HEAL;

constexpr Whole FIRST = 8, LAST = 2;

auto turned(
  Plate &plate, Match &match, Whole level, Whole rounds,
  const WORK::Share &share) -> Flag {
  for (Whole round = 0; round < rounds; ++round) {
    const Whole number = level * FIRST + round;
    if (!sought(plate, match, number, share) || !voted(plate, match, share))
      return false;
  }
  if (level == 0) grained(plate, match);
  return true;
}

}  // namespace

void PHOTO::TOOLS::HEAL::smoothed(Plate &plate) {
  const Vector<Grid> grids = halved(Grid(plate.grid));
  const Whole count = plate.grid.states.size();
  for (Whole part = 0; part < 3; ++part) {
    Vector<Float> values(count);
    for (Whole at = 0; at < count; ++at)
      if (plate.grid.states[at] == RIM) values[at] = plate.colours[at * 4 + part];
    solve(grids, values);
    for (Whole at = 0; at < count; ++at)
      if (plate.grid.states[at] == FREE) plate.colours[at * 4 + part] = values[at];
  }
}

auto PHOTO::TOOLS::HEAL::mended(Plate &plate, const WORK::Share &share) -> Flag {
  Vector<Plate> plates = {std::move(plate)};
  const Whole most = levels(plates.front());
  while (plates.size() <= most) plates.push_back(halved(plates.back()));
  while (!listed(plates.back()) && plates.size() > 1) plates.pop_back();
  ::Match match;
  Flag whole = true;
  for (Whole level = plates.size(); level-- > 0 && whole;) {
    Plate &one = plates[level];
    const Flag first = level + 1 == plates.size();
    if (!listed(one) || first) smoothed(one);
    if (std::ranges::count(one.sources, 1) == 0) continue;
    match = matched(one, first ? nullptr : &plates[level + 1], &match);
    whole = (first || voted(one, match, share)) &&
            ::turned(one, match, level, first ? FIRST : LAST + level, share);
  }
  plate = std::move(plates.front());
  return whole;
}
