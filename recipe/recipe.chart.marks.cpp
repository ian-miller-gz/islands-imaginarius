// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.chart.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using CHART::Tones;

constexpr Whole PARTS = 4;
constexpr Float FULL = 255, APART = 2, NEAR = 0.0001f;
constexpr Float LEAST = 0.1f, MOST = 9.99f;

auto inside(Float across, Float down) -> Float {
  const Float wall = 0.5f - std::abs(across), foot = 1.0f - down;
  const Float roof = (down - std::abs(across)) * std::sqrt(0.5f);
  return std::min({wall, foot, roof});
}

}  // namespace

void PHOTO::RECIPE::CHART::handle(
  Image &image, Float x, Float y, Float side, PICTURE::Colour fill,
  PICTURE::Colour rim) {
  const Float edge = std::max(1.0f, side / 11);
  const auto [west, north, east, south] =
    touched(image, {x - side / 2, y, side, side});
  for (Whole down = north; down < south; ++down)
    for (Whole across = west; across < east; ++across) {
      Whole all = 0, body = 0;
      for (Whole one = 0; one < ::PARTS * ::PARTS; ++one) {
        const Float px =
          Float(across) + (Float(one % ::PARTS) + 0.5f) / ::PARTS;
        const Float py = Float(down) + (Float(one / ::PARTS) + 0.5f) / ::PARTS;
        const Float deep = ::inside((px - x) / side, (py - y) / side) * side;
        all += deep > 0;
        body += deep > edge;
      }
      laid(image, across, down, rim, Float(all) / (::PARTS * ::PARTS));
      laid(image, across, down, fill, Float(body) / (::PARTS * ::PARTS));
    }
}

void PHOTO::RECIPE::CHART::knot(
  Image &image, Float x, Float y, Float side, Flag chosen,
  PICTURE::Colour ink) {
  const Float west = std::round(x - side / 2), north = std::round(y - side / 2);
  if (chosen) return filled(image, {west, north, side, side}, ink);
  const Float edge = std::max(1.0f, std::round(side / 7));
  filled(image, {west, north, side, edge}, ink);
  filled(image, {west, north + side - edge, side, edge}, ink);
  filled(image, {west, north + edge, edge, side - edge * 2}, ink);
  filled(image, {west + side - edge, north + edge, edge, side - edge * 2}, ink);
}

auto PHOTO::RECIPE::CHART::places(const Tones &tones) -> std::array<Float, 3> {
  const auto &[black, middle, white] = tones;
  const Float grey = black + (white - black) * std::pow(0.5f, middle);
  return {black / ::FULL, grey / ::FULL, white / ::FULL};
}

auto PHOTO::RECIPE::CHART::nearest(const Tones &tones, Float along) -> Whole {
  const std::array<Float, 3> all = places(tones);
  Whole found = 0;
  for (Whole one = 1; one < all.size(); ++one) {
    const Float now = std::abs(all[one] - along);
    const Float least = std::abs(all[found] - along);
    if (now < least || (now == least && along > all[one])) found = one;
  }
  return found;
}

auto PHOTO::RECIPE::CHART::pulled(Tones tones, Whole handle, Float along)
  -> Tones {
  auto &[black, middle, white] = tones;
  const Float level = std::round(along * ::FULL);
  if (handle == 0) black = std::clamp(level, 0.0f, white - ::APART);
  if (handle == 2) white = std::clamp(level, black + ::APART, ::FULL);
  if (handle != 1) return tones;
  const Float part =
    std::clamp((along * ::FULL - black) / (white - black), ::NEAR, 1 - ::NEAR);
  const Float made = std::log(part) / std::log(0.5f);
  middle = std::round(std::clamp(made, ::LEAST, ::MOST) * 100) / 100;
  return tones;
}
