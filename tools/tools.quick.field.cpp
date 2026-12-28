// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.quick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::QUICK;
using namespace PHOTO::PICTURE;

auto scaled(const Stroke &stroke, Whole level) -> Vector<Spot> {
  const double by = 1.0 / double(1 << level), step = stroke.size * by / 4;
  Vector<Spot> spots;
  for (const Spot spot : stroke.spots) {
    const Spot to{spot.x * by, spot.y * by};
    if (
      spots.empty() ||
      std::hypot(to.x - spots.back().x, to.y - spots.back().y) >= step)
      spots.push_back(to);
  }
  return spots;
}

auto held(double least, double most, Whole size) -> std::pair<Wide, Wide> {
  const Wide all = Wide(size);
  const Wide from = Wide(std::floor(least)), to = Wide(most) + 1;
  const Wide air = std::max<Wide>((Wide(LONGEST) - (to - from)) / 2, 0);
  const Wide first = std::clamp<Wide>(from - air, 0, all - 1);
  return {first, std::clamp<Wide>(to + air, first + 1, all)};
}

auto about(const Vector<Spot> &spots, double reach, Size size) -> Window {
  const auto [west, east] = std::ranges::minmax(spots, {}, &Spot::x);
  const auto [north, south] = std::ranges::minmax(spots, {}, &Spot::y);
  const auto [left, right] = ::held(west.x - reach, east.x + reach, size.w);
  const auto [top, foot] = ::held(north.y - reach, south.y + reach, size.h);
  return {{left, top}, {right, foot}};
}

}  // namespace

auto PHOTO::TOOLS::QUICK::field(
  const Stroke &stroke, Whole level, Size size, const Selection &standing,
  const WORK::Share &share) -> Field {
  const Vector<Spot> spots = ::scaled(stroke, level);
  Field made{.tip = stroke.size / Float(1 << level)};
  const double half = std::max(double(made.tip) / 2, 0.75);
  made.window = ::about(spots, half, size);
  made.wide = Whole(made.window.to.x - made.window.from.x);
  made.high = Whole(made.window.to.y - made.window.from.y);
  tell(made, spots, stroke.firm, share);
  if (!standing) return made;
  const Wide times = Wide{1} << level;
  for (Whole at = 0; at < made.lies.size(); ++at) {
    const Wide x = made.window.from.x + Wide(at % made.wide);
    const Wide y = made.window.from.y + Wide(at / made.wide);
    if (chosen(*standing, {x * times, y * times})) made.lies[at] |= HELD;
  }
  return made;
}
