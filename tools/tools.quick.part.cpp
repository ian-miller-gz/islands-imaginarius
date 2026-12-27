// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.quick.plane.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::QUICK;
using PICTURE::Window;

constexpr Whole ROUNDS = 150;
constexpr Float EDGE = 1.2f;
constexpr Float LEAST = 0.1f;
constexpr Float STEEP = 12;
constexpr Float WAY = 1.5f;
constexpr Float BEYOND = 2, SURE = -9;
constexpr Byte IN = 1, JOINED = 2;

auto reached(const Field &field) -> Window {
  const Integer wide = Integer(field.wide);
  Window box{{wide, Integer(field.high)}, {0, 0}};
  for (Whole at = 0; at < field.costs.size(); ++at) {
    if (field.costs[at] >= 1) continue;
    const Integer x = Integer(at) % wide, y = Integer(at) / wide;
    box.from = {std::min(box.from.x, x), std::min(box.from.y, y)};
    box.to = {std::max(box.to.x, x + 1), std::max(box.to.y, y + 1)};
  }
  return box;
}

auto lean(const Field &field, Whole at) -> Float {
  if ((field.lies[at] & CORE) != 0) return ::SURE;
  if (field.costs[at] >= 1) return ::BEYOND;
  return 1 - 2 * field.likes[at] + ::WAY * field.costs[at];
}

auto firm(const Field &field, Whole at) -> Float {
  const Whole x = at % field.wide, y = at / field.wide;
  int change = 0;
  if (x + 1 < field.wide) change = apart(field.calm[at], field.calm[at + 1]);
  if (y + 1 < field.high)
    change =
      std::max(change, apart(field.calm[at], field.calm[at + field.wide]));
  const Float part = Float(change) / ::STEEP;
  return ::EDGE * (::LEAST + (1 - ::LEAST) * std::exp(-part * part));
}

void joined(Field &field) {
  Vector<Whole> open;
  const auto go = [&](Whole at) {
    if (field.found[at] != IN) return;
    field.found[at] = JOINED;
    open.push_back(at);
  };
  for (Whole at = 0; at < field.found.size(); ++at)
    if ((field.lies[at] & CORE) != 0) go(at);
  for (Whole one = 0; one < open.size(); ++one) {
    const Whole at = open[one], x = at % field.wide, y = at / field.wide;
    if (x > 0) go(at - 1);
    if (x + 1 < field.wide) go(at + 1);
    if (y > 0) go(at - field.wide);
    if (y + 1 < field.high) go(at + field.wide);
  }
  for (Byte &one : field.found) one = Byte(one == JOINED);
}

}  // namespace

void PHOTO::TOOLS::QUICK::part(Field &field) {
  const auto [from, to] = ::reached(field);
  field.found.assign(field.lies.size(), 0);
  if (to.x <= from.x) return;
  const Whole wide = Whole(to.x - from.x), high = Whole(to.y - from.y);
  PLANE::Plane plane = PLANE::plane(wide, high);
  const auto each = [&](auto &&act) {
    for (Whole y = 0; y < high; ++y)
      for (Whole x = 0; x < wide; ++x)
        act(
          (y + 1) * plane.wide + x + 1,
          (Whole(from.y) + y) * field.wide + Whole(from.x) + x);
  };
  each([&](Whole one, Whole at) {
    plane.lean[one] = ::lean(field, at);
    plane.part[one] = plane.ahead[one] = Float(plane.lean[one] < 0);
    const Flag last = one % plane.wide == wide || one / plane.wide == high;
    plane.firm[one] = last ? 0 : ::firm(field, at);
  });
  PLANE::settle(plane, ::ROUNDS);
  each([&](Whole one, Whole at) {
    field.found[at] = plane.part[one] > 0.5f ? IN : 0;
  });
  ::joined(field);
}
