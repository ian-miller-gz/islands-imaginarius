// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "resample.block.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;
using PICTURE::SIDE;

constexpr Float PART = 1.0f / PALETTE::WHOLE;

void load(const PICTURE::Colour *from, Whole count, Dot *to) {
  for (Whole one = 0; one < count; ++one) {
    const Float alpha = Float(from[one].alpha) * ::PART;
    const Dot straight = {
      Float(from[one].red), Float(from[one].green), Float(from[one].blue),
      Float(PALETTE::WHOLE)};
    to[one] = straight * (alpha * ::PART);
  }
}

void load(const PICTURE::Channel *from, Whole count, Dot *to) {
  for (Whole one = 0; one < count; ++one)
    to[one] = Dot{0, 0, 0, Float(from[one]) * ::PART};
}

auto held(const PICTURE::Tiles &from, Whole tile) -> PICTURE::Tile {
  return PICTURE::at(from, tile);
}

auto held(const PICTURE::Cover &from, Whole tile) -> PICTURE::Shade {
  return PICTURE::shade(from, tile);
}

template <class Plane>
auto passed(const Plane &from, Integer y, Integer west, Integer east, Dot *to)
  -> Flag {
  Flag drawn = false;
  while (west < east) {
    const Whole x = Whole(west) % SIDE;
    const Whole count = std::min(SIDE - x, Whole(east - west));
    const auto tile = ::held(from, PICTURE::seat(from.size, {west, y}));
    if (tile)
      ::load(tile->data() + Whole(y) % SIDE * SIDE + x, count, to);
    else
      std::fill_n(to, count, Dot{});
    drawn = drawn || tile;
    west += Integer(count);
    to += count;
  }
  return drawn;
}

}  // namespace

auto PHOTO::RESAMPLE::row(
  const PICTURE::Tiles &from, Integer y, Integer west, Integer east, Dot *to)
  -> Flag {
  return ::passed(from, y, west, east, to);
}

auto PHOTO::RESAMPLE::row(
  const PICTURE::Cover &from, Integer y, Integer west, Integer east, Dot *to)
  -> Flag {
  return ::passed(from, y, west, east, to);
}
