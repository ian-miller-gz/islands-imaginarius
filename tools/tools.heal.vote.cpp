// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.heal.plate.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HEAL;

constexpr Whole RUN = 256;
constexpr Float EVEN = 2;
constexpr Integer FINE = 2;

void coloured(const Plate &plate, const Match &match, Whole at, Float *to) {
  const Integer wide = Integer(plate.grid.wide);
  Float least = NEVER, sum[3] = {}, all = 0;
  const auto each = [&](auto act) {
    for (Integer y = -REACH; y <= REACH; ++y)
      for (Integer x = -REACH; x <= REACH; ++x) {
        const Integer by = y * wide + x;
        const Whole aim = Whole(Integer(at) + by);
        if (match.from[aim] != NONE)
          act(aim, Whole(Integer(match.from[aim]) - by));
      }
  };
  each([&](Whole aim, Whole) { least = std::min(least, match.costs[aim]); });
  each([&](Whole aim, Whole from) {
    const Float weight = plate.trusts[aim] *
                         std::exp((least - match.costs[aim]) / (least + EVEN));
    for (Whole part = 0; part < 3; ++part)
      sum[part] += weight * plate.colours[from * 4 + part];
    all += weight;
  });
  for (Whole part = 0; part < 3 && all > 0; ++part) to[part] = sum[part] / all;
}

auto smooth(
  const Plate &plate, const Vector<Float> &grains, Whole at, Whole part)
  -> Float {
  const Integer wide = Integer(plate.grid.wide);
  Float sum = 0, count = 0;
  for (Integer y = -FINE; y <= FINE; ++y)
    for (Integer x = -FINE; x <= FINE; ++x) {
      const Whole one = Whole(Integer(at) + y * wide + x);
      if (plate.grid.states[one] != FREE) continue;
      sum += grains[one * 4 + part];
      count += 1;
    }
  return sum / count;
}

}  // namespace

auto PHOTO::TOOLS::HEAL::voted(
  Plate &plate, const Match &match, const WORK::Share &share) -> Flag {
  const Whole count = plate.aims.size();
  Vector<Float> made(count * 4);
  const Flag whole = share((count + RUN - 1) / RUN, [&](Whole part) {
    for (Whole each = part * RUN; each < std::min(count, (part + 1) * RUN);
         ++each)
      if (plate.grid.states[plate.aims[each]] == FREE)
        ::coloured(plate, match, plate.aims[each], &made[each * 4]);
    return true;
  });
  if (!whole) return false;
  for (Whole each = 0; each < count; ++each)
    if (plate.grid.states[plate.aims[each]] == FREE)
      std::copy_n(&made[each * 4], 3, &plate.colours[plate.aims[each] * 4]);
  return true;
}

void PHOTO::TOOLS::HEAL::grained(Plate &plate, const Match &match) {
  Vector<Float> grains(plate.colours.size());
  const auto each = [&](auto act) {
    for (const Whole at : plate.aims)
      if (plate.grid.states[at] == FREE)
        for (Whole part = 0; part < 3; ++part) act(at, at * 4 + part, part);
  };
  each([&](Whole at, Whole to, Whole part) {
    grains[to] = plate.colours[match.from[at] * 4 + part] - plate.colours[to];
  });
  each([&](Whole at, Whole to, Whole part) {
    plate.colours[to] += grains[to] - ::smooth(plate, grains, at, part);
  });
}
