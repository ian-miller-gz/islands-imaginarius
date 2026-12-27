// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "resample.look.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;
using PICTURE::SIDE;

constexpr Whole COUNT = SIDE * SIDE;

void stepped(const Values &at, Values &made) {
  for (Whole one = 0; one < ::COUNT; ++one) {
    const Whole x = one % SIDE < SIDE - 1 ? one : one - 1;
    const Whole y = one < ::COUNT - SIDE ? one : one - SIDE;
    const Float right = at[x + 1] - at[x], below = at[y + SIDE] - at[y];
    made[one] = std::sqrt(right * right + below * below);
  }
}

auto parted(Float at, Float step, Float from, Float to) -> Float {
  const Float by = 1 / std::max(step, 1e-6f);
  const Float before = std::clamp((at - from) * by + 0.5f, 0.0f, 1.0f);
  const Float past = std::clamp((to - at) * by + 0.5f, 0.0f, 1.0f);
  return std::max(before + past - 1, 0.0f);
}

}  // namespace

void PHOTO::RESAMPLE::measure(
  Look &look, const Places &places, const PICTURE::Window &box) {
  ::stepped(places.x, look.across);
  ::stepped(places.y, look.down);
  const Float west = Float(box.from.x), north = Float(box.from.y);
  const Float east = Float(box.to.x), south = Float(box.to.y);
  const Float wide = std::max(east - west, Float(SIDE));
  const Float tall = std::max(south - north, Float(SIDE));
  for (Whole one = 0; one < ::COUNT; ++one)
    look.part[one] =
      places.x[one] < BEYOND / 2 || look.across[one] > wide ||
          look.down[one] > tall
        ? 0
        : ::parted(places.x[one], look.across[one], west, east) *
            ::parted(places.y[one], look.down[one], north, south);
}

auto PHOTO::RESAMPLE::within(
  const PICTURE::Window &window, PICTURE::Size size, Whole level)
  -> PICTURE::Window {
  const Integer half = Integer(1) << level;
  const auto side = [&](Integer from, Integer to, Whole whole) {
    const Integer past = (to + half - 1) / half;
    const Integer first = (from + half - 1) / half;
    const Integer last = to == Integer(whole) ? past : to / half;
    return first < last ? std::pair{first, last} : std::pair{from / half, past};
  };
  const auto [west, east] = side(window.from.x, window.to.x, size.w);
  const auto [north, south] = side(window.from.y, window.to.y, size.h);
  return {{west, north}, {east, south}};
}
