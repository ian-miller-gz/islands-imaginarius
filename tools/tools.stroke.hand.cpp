// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.stroke.form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::STROKE;

constexpr Float HALF = Float(PICTURE::SIDE) / 2.0f;
constexpr Float EDGE = 1.5f;
constexpr Float CORNER = 45.2549f;

auto box(const Leg &leg, Float reach) -> PICTURE::Window {
  const auto low = [&](Float a, Float b) {
    return Integer(std::floor(std::min(a, b) - reach));
  };
  const auto high = [&](Float a, Float b) {
    return Integer(std::ceil(std::max(a, b) + reach));
  };
  return {
    {low(leg.ax, leg.bx), low(leg.ay, leg.by)},
    {high(leg.ax, leg.bx), high(leg.ay, leg.by)}};
}

auto ground(Trail &trail, Whole tile) -> Ground & {
  auto &held = trail.grounds[tile];
  if (held == nullptr) held = std::make_unique<Ground>();
  return *held;
}

}  // namespace

auto PHOTO::TOOLS::STROKE::apart(const Leg &leg, Float x, Float y) -> Float {
  const Float wide = leg.bx - leg.ax, deep = leg.by - leg.ay;
  const Float square = wide * wide + deep * deep;
  const Float along = (x - leg.ax) * wide + (y - leg.ay) * deep;
  const Float part =
    square > 0.0f ? std::clamp(along / square, 0.0f, 1.0f) : 0.0f;
  return std::hypot(x - leg.ax - part * wide, y - leg.ay - part * deep);
}

void PHOTO::TOOLS::STROKE::hand(Trail &trail, const Leg &leg) {
  const Float reach = trail.tip.size / 2.0f + ::EDGE;
  for (const Whole tile : PICTURE::met(trail.size, ::box(leg, reach))) {
    const PICTURE::Cell at = PICTURE::corner(trail.size, tile);
    const Float gap = apart(leg, Float(at.x) + ::HALF, Float(at.y) + ::HALF);
    if (gap > reach + ::CORNER) continue;
    Ground &ground = ::ground(trail, tile);
    if (ground.whole) continue;
    if (ground.legs.empty()) trail.stale.push_back(tile);
    ground.legs.push_back(leg);
  }
}
