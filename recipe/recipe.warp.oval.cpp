// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>

#include "recipe.warp.hpp"

auto PHOTO::RECIPE::oval(const PICTURE::Window &bounds) -> Oval {
  const Float wide = Float(bounds.to.x - bounds.from.x) / 2.0f;
  const Float deep = Float(bounds.to.y - bounds.from.y) / 2.0f;
  return {
    {Float(bounds.from.x) + wide, Float(bounds.from.y) + deep}, {wide, deep}};
}

auto PHOTO::RECIPE::seat(const Oval &oval, Spot at) -> Seat {
  if (oval.half.x <= 0.0f || oval.half.y <= 0.0f) return {{}, 1.0f};
  const Spot from = {
    (at.x - oval.middle.x) / oval.half.x, (at.y - oval.middle.y) / oval.half.y};
  return {from, std::sqrt(from.x * from.x + from.y * from.y)};
}

auto PHOTO::RECIPE::moved(const Oval &oval, Spot at, Spot from, Spot to)
  -> Spot {
  return {
    at.x + oval.half.x * (to.x - from.x), at.y + oval.half.y * (to.y - from.y)};
}

auto PHOTO::RECIPE::drawn(
  const PICTURE::Window &bounds, Float amount,
  auto (*act)(Float radius, Float amount)->Float) -> Warp {
  return [oval = RECIPE::oval(bounds), amount, act](Spot at) -> Spot {
    const auto [from, radius] = seat(oval, at);
    if (radius >= 1.0f || radius <= 0.0f) return at;
    const Float part = act(radius, amount) / radius;
    return moved(oval, at, from, {from.x * part, from.y * part});
  };
}
