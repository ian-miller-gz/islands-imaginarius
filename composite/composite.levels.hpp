// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../work.hpp"
#include "composite.hpp"

namespace PHOTO::COMPOSITE {

constexpr Whole HALVES = 5;

struct Levels {
  std::array<PICTURE::Picture, HALVES + 1> pictures;
  std::array<PICTURE::Picture, HALVES + 1> sources;
};

auto halved(PICTURE::Size size, Whole times) -> PICTURE::Size;

auto halved(const std::array<PICTURE::Tile, 4> &tiles, PICTURE::Size inside)
  -> PICTURE::Tile;
auto halved(const std::array<PICTURE::Shade, 4> &shades, PICTURE::Size inside)
  -> PICTURE::Shade;

auto owed(const Levels &levels, const PICTURE::Picture &picture, Whole level)
  -> Whole;

void follow(
  Levels &levels, const PICTURE::Picture &picture, Whole level,
  const WORK::Share &share);

}  // namespace PHOTO::COMPOSITE
