// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.chart.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using CHART::Box;

auto height(const TABLE::Table &table, Float along) -> Float {
  const Float at = std::clamp(along, 0.0f, 1.0f) * 255.0f;
  const Whole level = Whole(at);
  const Float before = table.at[level], after = table.at[level + 1];
  return before + (at - Float(level)) * (after - before);
}

}  // namespace

void PHOTO::RECIPE::CHART::line(
  Image &image, const Box &box, const TABLE::Table &table, Float wide,
  PICTURE::Colour ink) {
  const auto placed = [&](Float x) {
    return box.y + (1 - ::height(table, (x - box.x) / box.w)) * box.h;
  };
  const auto [west, north, east, south] =
    touched(image, {box.x, box.y - wide, box.w, box.h + wide * 2});
  for (Whole x = west; x < east; ++x) {
    const Float from = placed(Float(x)), to = placed(Float(x) + 1);
    const Float middle = placed(Float(x) + 0.5f);
    const Float half = wide / 2 * std::hypot(1.0f, to - from);
    const Float high = std::min({from, to, middle - half});
    const Float low = std::max({from, to, middle + half});
    filled(image, {Float(x), high, 1, low - high}, ink);
  }
}
