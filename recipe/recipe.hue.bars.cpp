// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.hue.bars.hpp"

#include <algorithm>
#include <cmath>

#include "recipe.pixel.hpp"

namespace {
using namespace PHOTO;
using RECIPE::PIXEL::COUNT;

constexpr Float ROUND = 6.0f, DEGREES = 60.0f;

auto pure(Float sixth) -> RECIPE::TONE::Three {
  sixth -= std::floor(sixth / ::ROUND) * ::ROUND;
  return RECIPE::PIXEL::turned({1.0f, 1.0f, 0.0f}, sixth);
}

void put(Vector<PALETTE::Colour> &bar, const PICTURE::Strip &strip) {
  std::array<PALETTE::Colour, COUNT> made;
  PICTURE::store(strip, made.data());
  bar.insert(bar.end(), made.begin(), made.end());
}

}  // namespace

auto PHOTO::RECIPE::HUE::bars(
  const PICTURE::Recipe &recipe, Whole wide, Float middle) -> Bars {
  Bars bars;
  PICTURE::Strip strip;
  strip.alpha.fill(1.0f);
  for (Whole from = 0; from < wide; from += COUNT) {
    for (Whole at = 0; at < COUNT; ++at) {
      const Float part = (Float(from + at) + 0.5f) / Float(wide) - 0.5f;
      const TONE::Three one = ::pure(middle / ::DEGREES + part * ::ROUND);
      strip.red[at] = one.red;
      strip.green[at] = one.green;
      strip.blue[at] = one.blue;
    }
    ::put(bars.before, strip);
    if (recipe.point) recipe.point(strip);
    ::put(bars.after, strip);
  }
  bars.before.resize(wide);
  bars.after.resize(wide);
  return bars;
}
