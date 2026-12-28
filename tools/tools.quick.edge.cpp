// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.quick.edge.hpp"

#include <algorithm>

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::QUICK::EDGE;

constexpr Wide BAND = 3;
constexpr int PLAIN = 6;

struct Way {
  int cost = 0;
  Wide at = 0;
  Byte side = OUT;
};

struct Ways {
  Vector<Way> heap;
};

auto later(const Way &one, const Way &other) -> Flag {
  return one.cost > other.cost;
}

void opened(Sides &sides, Wide step) {
  const Sides before = sides;
  for (Wide at = 0; at < Wide(ALL); ++at) {
    const Wide place = step == 1 ? at % WIDE : at / WIDE;
    for (Wide by = -BAND; by <= BAND; ++by)
      if (
        place + by >= 0 && place + by < WIDE &&
        before[Whole(at + by * step)] != before[Whole(at)])
        sides[Whole(at)] = OPEN;
  }
}

void gone(Ways &ways, const Sides &sides, const Inks &inks, const Way &from) {
  const Wide x = from.at % WIDE, y = from.at / WIDE;
  const auto go = [&](Flag inside, Wide to) {
    if (!inside || sides[Whole(to)] != OPEN) return;
    const int change =
      TOOLS::QUICK::apart(inks[Whole(from.at)], inks[Whole(to)]);
    ways.heap.push_back({from.cost + PLAIN + change, to, from.side});
    std::ranges::push_heap(ways.heap, later);
  };
  go(x > 0, from.at - 1);
  go(x + 1 < WIDE, from.at + 1);
  go(y > 0, from.at - WIDE);
  go(y + 1 < WIDE, from.at + WIDE);
}

}  // namespace

void PHOTO::TOOLS::QUICK::EDGE::settle(Sides &sides, const Inks &inks) {
  const Sides plain = sides;
  ::opened(sides, 1);
  ::opened(sides, WIDE);
  Ways ways;
  for (Wide at = 0; at < Wide(ALL); ++at)
    if (sides[Whole(at)] != OPEN)
      ::gone(ways, sides, inks, {0, at, sides[Whole(at)]});
  while (!ways.heap.empty()) {
    std::ranges::pop_heap(ways.heap, ::later);
    const Way way = ways.heap.back();
    ways.heap.pop_back();
    if (sides[Whole(way.at)] != OPEN) continue;
    sides[Whole(way.at)] = way.side;
    ::gone(ways, sides, inks, way);
  }
  for (Whole at = 0; at < ALL; ++at)
    if (sides[at] == OPEN) sides[at] = plain[at];
}
