// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.heal.plate.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HEAL;

constexpr Whole RUN = 256;
constexpr Whole CHANCES = 5;
constexpr Float FAR = 60;
constexpr Whole STEPS[] = {4, 2, 1};

struct Search {
  const Plate &plate;
  Whole aim, from = NONE;
  Float cost = NEVER;

  void ask(Whole source) {
    if (source >= plate.sources.size() || plate.sources[source] == 0) return;
    const Integer wide = Integer(plate.grid.wide);
    const Integer x = Integer(source) % wide - Integer(aim) % wide;
    const Integer y = Integer(source) / wide - Integer(aim) / wide;
    const Float way = Float(x * x + y * y) / Float(wide * wide) * FAR;
    if (way >= cost) return;
    const Float made = way + apart(plate, aim, source, cost - way);
    if (made < cost) cost = made, from = source;
  }

  void wander(Whole round) {
    const Whole wide = plate.grid.wide, deep = plate.grid.deep;
    Integer far = Integer(std::max(wide, deep));
    for (Whole each = 0; each < CHANCES && far > 0; ++each, far /= 3) {
      const Whole drawn = chance(aim, round * CHANCES + each);
      const Whole span = Whole(2 * far + 1);
      const Integer x = Integer(from % wide) + Integer(drawn % span) - far;
      const Integer y =
        Integer(from / wide) + Integer(drawn / span % span) - far;
      if (x < 0 || y < 0 || x >= Integer(wide) || y >= Integer(deep)) continue;
      ask(Whole(y) * wide + Whole(x));
    }
  }
};

}  // namespace

auto PHOTO::TOOLS::HEAL::sought(
  const Plate &plate, Match &match, Whole round, const WORK::Share &share)
  -> Flag {
  const Whole count = plate.aims.size(), wide = plate.grid.wide;
  for (const Whole step : ::STEPS) {
    const Match last = match;
    const Flag whole = share((count + RUN - 1) / RUN, [&](Whole part) {
      for (Whole each = part * RUN; each < std::min(count, (part + 1) * RUN);
           ++each) {
        const Whole aim = plate.aims[each];
        ::Search search{plate, aim};
        search.ask(last.from[aim]);
        for (const Whole by : {step, step * wide}) {
          if (aim >= by) search.ask(last.from[aim - by] + by);
          if (aim + by < last.from.size() && last.from[aim + by] >= by)
            search.ask(last.from[aim + by] - by);
        }
        search.wander(round * 3 + step);
        match.from[aim] = search.from;
        match.costs[aim] = search.cost;
      }
      return true;
    });
    if (!whole) return false;
  }
  return true;
}
