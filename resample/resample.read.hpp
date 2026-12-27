// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>
#include <span>

#include "resample.matrix.hpp"

namespace PHOTO::RESAMPLE {

struct Places {
  std::array<Float, PICTURE::SIDE * PICTURE::SIDE> x, y;
};
constexpr Float BEYOND = -1e9f;

using Way =
  std::function<void(PICTURE::Cell corner, Whole level, Places &places)>;

auto way(const Matrix &lie) -> Way;

using Planes = std::span<const PICTURE::Tiles>;
using Covers = std::span<const PICTURE::Cover>;

auto read(
  Planes from, const Places &places, Reading reading,
  const PICTURE::Window &box) -> PICTURE::Tile;

auto read(Planes from, const Places &places, Reading reading) -> PICTURE::Tile;

auto shade(
  Covers from, const Places &places, Reading reading = PICTURE::BILINEAR)
  -> PICTURE::Shade;

}  // namespace PHOTO::RESAMPLE
