// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <numbers>

#include "recipe.halftone.hpp"
#include "recipe.swept.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;
using RECIPE::Lane;
using RECIPE::Reader;
using RECIPE::Screen;

constexpr Float CLOSEST = 3;
constexpr std::array<Float, 3> ANGLES = {108, 162, 90};

auto light(const Screen &screen, Integer x, Integer y) -> Float {
  const auto [u, v] = RECIPE::turned(screen, Float(x) + 0.5f, Float(y) + 0.5f);
  const Integer across = Integer(std::floor(u + 0.5f));
  const Integer down = Integer(std::floor(v + 0.5f));
  Float dark = 0.0f;
  for (Integer row = down - 1; row <= down + 1; ++row)
    for (Integer at = across - 1; at <= across + 1; ++at) {
      const Float radius =
        screen.radii
          [Whole(row - screen.north) * screen.wide + Whole(at - screen.west)];
      const Float wide = u - Float(at), deep = v - Float(row);
      const Float square =
        (wide * wide + deep * deep) * screen.pitch * screen.pitch;
      if (square >= (radius + 0.5f) * (radius + 0.5f)) continue;
      const Float ink = std::min(radius - std::sqrt(square) + 0.5f, 1.0f);
      dark = std::max(dark, ink * std::min(2.0f * radius, 1.0f));
    }
  return 1.0f - dark;
}

void laid(Reader &from, Float pitch, Field &to) {
  std::array<Screen, 3> screens;
  for (Whole one = 0; one < screens.size(); ++one)
    screens[one] = RECIPE::screen(
      from, {.channel = one, .angle = ::ANGLES[one], .pitch = pitch},
      to.window);
  RECIPE::swept(to, [&](Integer x, Integer y) {
    const Float alpha = RECIPE::pixel(from, x, y)[3];
    if (alpha <= 0.0f) return Lane{};
    return Lane{
      alpha * ::light(screens[0], x, y), alpha * ::light(screens[1], x, y),
      alpha * ::light(screens[2], x, y), alpha};
  });
}

}  // namespace

auto PHOTO::RECIPE::screened(Float radius) -> Gather {
  return
    [pitch = radius * std::numbers::sqrt2_v<Float>](Reader &from, Field &to) {
      if (pitch < ::CLOSEST)
        read(from, 0, to.window, to);
      else
        ::laid(from, pitch, to);
    };
}
