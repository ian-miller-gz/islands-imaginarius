// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../cartridge.hpp"
#include "dock.internal.hpp"

namespace {
using namespace PHOTO::DOCK;

struct Sides {
  Whole over = PHOTO::NONE, under = PHOTO::NONE;
};

auto beside(const Vector<Want> &wants, Whole bar) -> Sides {
  Sides sides;
  for (Whole at = 0; at < wants.size(); ++at) {
    if (!open(wants[at])) continue;
    if (at <= bar) sides.over = at;
    if (at > bar && sides.under == PHOTO::NONE) sides.under = at;
  }
  return sides;
}

void settle(Vector<Want> &wants, const Vector<Float> &depths) {
  Float shares = 0, space = 0;
  for (Whole at = 0; at < wants.size(); ++at) {
    if (!open(wants[at])) continue;
    shares += wants[at].share;
    space += depths[at];
  }
  for (Whole at = 0; at < wants.size(); ++at)
    if (open(wants[at]) && depths[at] > 0)
      wants[at].share = depths[at] * shares / space;
}

}  // namespace

auto PHOTO::DOCK::pulled(
  const Vector<Want> &wants, Float room, Whole bar, Float by) -> Vector<Want> {
  const auto [over, under] = ::beside(wants, bar);
  if (over == NONE || under == NONE) return wants;
  Vector<Float> depths = share(wants, room);
  const Float up = std::min(0.f, wants[over].least - depths[over]);
  const Float down = std::max(0.f, depths[under] - wants[under].least);
  const Float moved = std::round(std::clamp(by, up, down));
  if (moved == 0) return wants;
  Vector<Want> after = wants;
  depths[over] += moved;
  depths[under] -= moved;
  if (after.size() > TAKER) after[TAKER].wanted = 0;
  ::settle(after, depths);
  return after;
}
