// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.heal.plate.hpp"

namespace {
using namespace PHOTO;

auto doubled(Whole at, Whole held, Whole wide, Whole half) -> Whole {
  const Whole x = at % wide, y = at / wide;
  return (2 * (held / half) - 1 + (y + 1) % 2) * wide + 2 * (held % half) - 1 +
         (x + 1) % 2;
}

}  // namespace

auto PHOTO::TOOLS::HEAL::matched(
  const Plate &plate, const Plate *coarse, const Match *match) -> Match {
  const Whole count = plate.grid.states.size(), wide = plate.grid.wide;
  Match made{Vector<Whole>(count, NONE), Vector<Float>(count)};
  Vector<Whole> sources;
  for (Whole at = 0; at < count; ++at)
    if (plate.sources[at] != 0) sources.push_back(at);
  for (const Whole aim : plate.aims) {
    Whole from = NONE;
    if (coarse != nullptr) {
      const Whole x = aim % wide, y = aim / wide, half = coarse->grid.wide;
      const Whole held = match->from[(y + 1) / 2 * half + (x + 1) / 2];
      if (held != NONE) from = ::doubled(aim, held, wide, half);
    }
    if (from >= count || plate.sources[from] == 0)
      from = sources[chance(aim, count) % sources.size()];
    made.from[aim] = from;
  }
  return made;
}
