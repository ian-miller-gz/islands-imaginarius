// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.chance.hpp"
#include "recipe.crystallize.hpp"
#include "recipe.swept.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;
using RECIPE::Lane;
using RECIPE::Point;
using RECIPE::Reader;
using RECIPE::Squares;

constexpr Float STRAY = 0.8f;

auto strayed(Integer x, Integer y, std::uint32_t seed) -> Float {
  const Float chance = RECIPE::chance(std::uint32_t(x), std::uint32_t(y), seed);
  return 0.5f + ::STRAY * (chance - 0.5f);
}

auto point(Reader &from, Float cell, std::uint32_t seed, Integer x, Integer y)
  -> Point {
  const Float wide = (Float(x) + ::strayed(x, y, 2 * seed)) * cell;
  const Float deep = (Float(y) + ::strayed(x, y, 2 * seed + 1)) * cell;
  const Float halvings = std::max(std::floor(std::log2(cell)) - 1.0f, 0.0f);
  const Whole coarser = std::min(Whole(halvings), RECIPE::COARSEST);
  return {wide, deep, RECIPE::linear(from, coarser, wide, deep)};
}

auto listed(
  Reader &from, Float cell, std::uint32_t seed, const PICTURE::Window &window)
  -> Squares {
  Squares made{
    RECIPE::square(window.from.x, cell) - RECIPE::REACH,
    RECIPE::square(window.from.y, cell) - RECIPE::REACH,
    0,
    {}};
  const Integer east = RECIPE::square(window.to.x - 1, cell) + RECIPE::REACH;
  const Integer south = RECIPE::square(window.to.y - 1, cell) + RECIPE::REACH;
  made.wide = Whole(east - made.west + 1);
  for (Integer y = made.north; y <= south; ++y)
    for (Integer x = made.west; x <= east; ++x)
      made.points.push_back(::point(from, cell, seed, x, y));
  return made;
}

void laid(Reader &from, Float cell, std::uint32_t seed, Field &to) {
  if (to.red.empty()) return;
  const Squares all = ::listed(from, cell, seed, to.window);
  RECIPE::swept(
    to, [&](Integer x, Integer y) { return RECIPE::nearest(all, cell, x, y); });
}

}  // namespace

auto PHOTO::RECIPE::crystals(Float cell, std::uint32_t seed) -> Gather {
  return [cell, seed](Reader &from, Field &to) {
    if (cell < 1.0f)
      read(from, 0, to.window, to);
    else
      ::laid(from, cell, seed, to);
  };
}
