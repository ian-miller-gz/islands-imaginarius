// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O3")
#include "tools.quick.plane.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using PHOTO::TOOLS::QUICK::PLANE::Plane;

constexpr Float STRIDE = 0.35f;
constexpr Float SLANT = 1.41421356f;

void pushed(Plane &plane, Whole row) {
  const Whole wide = plane.wide;
  const Float *ahead = plane.ahead.data() + row;
  const Float *firm = plane.firm.data() + row;
  Float *across = plane.across.data() + row, *down = plane.down.data() + row;
  for (Whole x = 1; x + 1 < wide; ++x) {
    const Float most = firm[x], here = ahead[x];
    const Float east =
      std::clamp(across[x] + STRIDE * (ahead[x + 1] - here), -most, most);
    const Float south =
      std::clamp(down[x] + STRIDE * (ahead[x + wide] - here), -most, most);
    const Float past =
      std::max(std::abs(east) + std::abs(south) - SLANT * most, 0.0f) / 2;
    across[x] = east - std::copysign(past, east);
    down[x] = south - std::copysign(past, south);
  }
}

void filled(Plane &plane, Whole row) {
  const Whole wide = plane.wide;
  const Float *across = plane.across.data() + row;
  const Float *down = plane.down.data() + row, *above = down - wide;
  const Float *lean = plane.lean.data() + row;
  Float *part = plane.part.data() + row, *ahead = plane.ahead.data() + row;
  for (Whole x = 1; x + 1 < wide; ++x) {
    const Float flow = across[x] - across[x - 1] + down[x] - above[x];
    const Float before = part[x];
    const Float now =
      std::clamp(before + STRIDE * (flow - lean[x]), 0.0f, 1.0f);
    part[x] = now;
    ahead[x] = 2 * now - before;
  }
}

}  // namespace

auto PHOTO::TOOLS::QUICK::PLANE::plane(Whole wide, Whole high) -> Plane {
  Plane made{.wide = wide + 2, .high = high + 2};
  for (Vector<Float> *one :
       {&made.part, &made.ahead, &made.across, &made.down, &made.lean,
        &made.firm})
    one->assign(made.wide * made.high, 0);
  return made;
}

void PHOTO::TOOLS::QUICK::PLANE::settle(Plane &plane, Whole rounds) {
  const Whole last = (plane.high - 1) * plane.wide;
  for (Whole round = 0; round < rounds; ++round) {
    for (Whole row = plane.wide; row < last; row += plane.wide)
      ::pushed(plane, row);
    for (Whole row = plane.wide; row < last; row += plane.wide)
      ::filled(plane, row);
  }
}
