// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <memory>

#include "resample.block.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;

constexpr Float FULL = PALETTE::WHOLE;

auto byte(Float value) -> PICTURE::Channel {
  return PICTURE::Channel(std::int32_t(value + 0.5f));
}

}  // namespace

auto PHOTO::RESAMPLE::held(Dot dot) -> Dot {
  const Float alpha = std::clamp(dot[3], 0.0f, 1.0f);
  return Dot{
    std::clamp(dot[0], 0.0f, alpha), std::clamp(dot[1], 0.0f, alpha),
    std::clamp(dot[2], 0.0f, alpha), alpha};
}

auto PHOTO::RESAMPLE::tile(const Dots &dots) -> PICTURE::Tile {
  auto made = std::make_shared<PICTURE::Pixels>();
  Flag drawn = false;
  for (Whole one = 0; one < dots.size(); ++one) {
    const PICTURE::Channel alpha = ::byte(dots[one][3] * ::FULL);
    if (alpha == 0) continue;
    const Dot straight = dots[one] * (::FULL / dots[one][3]);
    (*made)[one] = {
      ::byte(straight[0]), ::byte(straight[1]), ::byte(straight[2]), alpha};
    drawn = true;
  }
  return drawn ? PICTURE::Tile(std::move(made)) : nullptr;
}

auto PHOTO::RESAMPLE::shade(const Dots &dots) -> PICTURE::Shade {
  PICTURE::Cells made;
  for (Whole one = 0; one < dots.size(); ++one)
    made[one] = ::byte(dots[one][3] * ::FULL);
  return PICTURE::shade(made);
}
