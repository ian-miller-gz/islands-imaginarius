// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.heal.plate.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Channel;
using TOOLS::HEAL::FREE, TOOLS::HEAL::RIM;

constexpr Whole BRIDGED = 5, LEAST = 40;
}  // namespace

auto PHOTO::TOOLS::HEAL::levels(const Plate &plate) -> Whole {
  Vector<Channel> states = plate.grid.states;
  const Whole wide = plate.grid.wide;
  Whole deep = 0;
  for (Flag left = true; left; ++deep) {
    left = false;
    const Vector<Channel> last = states;
    for (Whole at = wide; at + wide < states.size(); ++at) {
      if (last[at] != FREE) continue;
      const Flag bound = last[at - 1] == RIM || last[at + 1] == RIM ||
                         last[at - wide] == RIM || last[at + wide] == RIM;
      if (bound) states[at] = RIM, left = true;
    }
  }
  Whole made = 0, side = std::min(plate.grid.wide, plate.grid.deep);
  for (; deep > BRIDGED << made && side >> (made + 1) >= LEAST; ++made) {
  }
  return made;
}
