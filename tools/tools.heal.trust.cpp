// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.heal.plate.hpp"

namespace {
using namespace PHOTO;

constexpr Float FADING = 0.7f;
constexpr Float LEAST = 0.02f;
}  // namespace

void PHOTO::TOOLS::HEAL::trusted(Plate &plate) {
  const Whole wide = plate.grid.wide, count = plate.grid.states.size();
  Vector<Float> &trusts = plate.trusts;
  trusts.resize(count);
  for (Whole at = 0; at < count; ++at)
    trusts[at] = plate.grid.states[at] == RIM    ? 1.0f
                 : plate.grid.states[at] == FREE ? LEAST
                                                 : 0.0f;
  const auto handed = [&](Whole at, Whole beside, Whole above) {
    if (plate.grid.states[at] != FREE) return;
    const Float most = std::max(trusts[beside], trusts[above]);
    trusts[at] = std::max(trusts[at], most * FADING);
  };
  for (Whole at = wide; at < count; ++at) handed(at, at - 1, at - wide);
  for (Whole at = count - wide; at-- > 0;) handed(at, at + 1, at + wide);
}
