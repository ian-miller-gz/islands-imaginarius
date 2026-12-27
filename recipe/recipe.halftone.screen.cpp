// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <numbers>

#include "recipe.halftone.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Lane;
using RECIPE::Reader;
using RECIPE::Screen;
using RECIPE::Spot;

constexpr Integer BORDER = 2;
constexpr Float FULL = std::numbers::sqrt2_v<Float> / 2.0f;

auto radius(Reader &from, const Screen &screen, Whole channel, Spot at)
  -> Float {
  const Whole coarser =
    std::min(Whole(std::floor(std::log2(screen.pitch))), RECIPE::COARSEST);
  const Lane lane = RECIPE::linear(
    from, coarser, (at.x * screen.cosine - at.y * screen.sine) * screen.pitch,
    (at.x * screen.sine + at.y * screen.cosine) * screen.pitch);
  if (lane[3] <= 0.0f) return 0.0f;
  const Float size = RECIPE::dotted(1.0f - lane[int(channel)] / lane[3]);
  const Float merged = std::max(size - 0.5f, 0.0f) / (::FULL - 0.5f);
  return size * screen.pitch + 0.5f * merged;
}

struct Reach {
  Spot least{1e9f, 1e9f}, most{-1e9f, -1e9f};
};

auto reach(const Screen &screen, const PICTURE::Window &window) -> Reach {
  Reach made;
  for (const Integer y : {window.from.y, window.to.y})
    for (const Integer x : {window.from.x, window.to.x}) {
      const Spot at = RECIPE::turned(screen, Float(x), Float(y));
      made.least = {std::min(made.least.x, at.x), std::min(made.least.y, at.y)};
      made.most = {std::max(made.most.x, at.x), std::max(made.most.y, at.y)};
    }
  return made;
}

}  // namespace

auto PHOTO::RECIPE::turned(const Screen &screen, Float x, Float y) -> Spot {
  return {
    (x * screen.cosine + y * screen.sine) / screen.pitch,
    (y * screen.cosine - x * screen.sine) / screen.pitch};
}

auto PHOTO::RECIPE::screen(
  Reader &from, const Grid &grid, const PICTURE::Window &window) -> Screen {
  const Float angle = grid.angle * std::numbers::pi_v<Float> / 180.0f;
  Screen made{std::cos(angle), std::sin(angle), grid.pitch, 0, 0, 0, {}};
  const auto [least, most] = ::reach(made, window);
  made.west = Integer(std::floor(least.x)) - ::BORDER;
  made.north = Integer(std::floor(least.y)) - ::BORDER;
  const Integer east = Integer(std::ceil(most.x)) + ::BORDER;
  const Integer south = Integer(std::ceil(most.y)) + ::BORDER;
  made.wide = Whole(east - made.west + 1);
  for (Integer v = made.north; v <= south; ++v)
    for (Integer u = made.west; u <= east; ++u)
      made.radii.push_back(
        ::radius(from, made, grid.channel, {Float(u), Float(v)}));
  return made;
}
