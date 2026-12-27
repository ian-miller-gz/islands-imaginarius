// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

#include "tools.quick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::QUICK;

constexpr Float REACH = 1;
constexpr Float PLAIN = 0.03f;
constexpr Float CALM = 6, EDGE = 20;
constexpr Float SURE = 0.8f;
constexpr Float DOUBT = 1.5f;
constexpr Float UNLIKE = 1.5f;
constexpr Float FINE = 4096;
constexpr Float SLANT = 1.41421356f;

struct Step {
  Integer x = 0, y = 0;
  Float long_ = 1;
};
constexpr Step STEPS[] = {{1, 0, 1},      {-1, 0, 1},     {0, 1, 1},
                          {0, -1, 1},     {1, 1, SLANT},  {-1, 1, SLANT},
                          {1, -1, SLANT}, {-1, -1, SLANT}};

struct Queue {
  Vector<Vector<Whole>> places;
  Vector<std::uint32_t> costs;
};

void push(Queue &queue, Whole at, Float cost) {
  const Whole place = Whole(cost * ::FINE);
  if (place >= queue.places.size() || place >= queue.costs[at]) return;
  queue.costs[at] = std::uint32_t(place);
  queue.places[place].push_back(at);
}

auto unlike(const Field &field, Whole at) -> Float {
  const Float doubt = ::DOUBT * std::max(0.0f, ::SURE - field.broad[at]);
  return (::PLAIN + doubt) / field.tip +
         ::UNLIKE * std::max(0.0f, 1 - 2 * field.likes[at]);
}

auto steep(int change) -> Float {
  const Float more = std::max(Float(change) - ::CALM, 0.0f) / ::EDGE;
  return more * more;
}

void walked(Queue &queue, const Field &field, Whole at, Flag taken) {
  const Integer x = Integer(at % field.wide), y = Integer(at / field.wide);
  const Float before = Float(queue.costs[at]) / ::FINE;
  for (const auto &[across, down, far] : ::STEPS) {
    const Integer east = x + across, south = y + down;
    if (
      east < 0 || south < 0 || east >= Integer(field.wide) ||
      south >= Integer(field.high))
      continue;
    const Whole to = Whole(south) * field.wide + Whole(east);
    const Byte lie = field.lies[to];
    if (taken && (lie & HELD) == 0) continue;
    const Float cost =
      ::unlike(field, to) + ::steep(apart(field.calm[at], field.calm[to]));
    ::push(queue, to, before + far * cost);
  }
}

}  // namespace

void PHOTO::TOOLS::QUICK::grow(Field &field, Flag taken) {
  const Whole all = field.lies.size();
  Queue queue{
    Vector<Vector<Whole>>(Whole(::REACH * ::FINE)),
    Vector<std::uint32_t>(all, std::numeric_limits<std::uint32_t>::max())};
  for (Whole at = 0; at < all; ++at)
    if ((field.lies[at] & CORE) != 0) ::push(queue, at, 0);
  for (Whole place = 0; place < queue.places.size(); ++place)
    for (Whole one = 0; one < queue.places[place].size(); ++one)
      if (const Whole at = queue.places[place][one]; queue.costs[at] == place)
        ::walked(queue, field, at, taken);
  field.costs.resize(all);
  for (Whole at = 0; at < all; ++at)
    field.costs[at] = std::min(Float(queue.costs[at]) / ::FINE, ::REACH);
}
