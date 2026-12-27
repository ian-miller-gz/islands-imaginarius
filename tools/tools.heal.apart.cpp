// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.heal.plate.hpp"

auto PHOTO::TOOLS::HEAL::chance(Whole one, Whole other) -> Whole {
  Whole made = one * 0x9e3779b97f4a7c15 + other * 0xbf58476d1ce4e5b9;
  made ^= made >> 31;
  made *= 0x94d049bb133111eb;
  return (made ^ made >> 29) >> 8;
}

auto PHOTO::TOOLS::HEAL::apart(
  const Plate &plate, Whole one, Whole other, Float most) -> Float {
  const Integer wide = Integer(plate.grid.wide);
  Float sum = 0, count = 0;
  const Float *colours = plate.colours.data();
  for (Integer y = -REACH; y <= REACH; ++y) {
    const Integer row = y * wide - REACH;
    const Float *here = colours + (Integer(one) + row) * 4;
    const Float *there = colours + (Integer(other) + row) * 4;
    const Float *trust = plate.trusts.data() + Integer(one) + row;
    for (Integer x = 0; x <= 2 * REACH; ++x, here += 4, there += 4) {
      const Float red = here[0] - there[0], green = here[1] - there[1];
      const Float blue = here[2] - there[2];
      sum += trust[x] * (red * red + green * green + blue * blue);
      count += trust[x];
    }
    if (sum > most * 3 * Float((2 * REACH + 1) * (2 * REACH + 1))) return NEVER;
  }
  return count > 0 ? sum / (3 * count) : 0;
}
