// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.levels.hpp"

namespace PHOTO::COMPOSITE {

struct Half {
  Whole layer = NONE;
  Flag mask = false;
  Whole tile = 0;
  Flag made = false;
  PICTURE::Tile laid = nullptr;
  PICTURE::Shade shade = nullptr;
};

auto under(PICTURE::Size size, Whole tile) -> std::array<Whole, 4>;

auto edged(const std::array<PICTURE::Tile, 4> &tiles, PICTURE::Size inside)
  -> PICTURE::Tile;

auto halves(const PICTURE::Picture &before, const PICTURE::Picture &now)
  -> Vector<Half>;

void make(Half &half, const PICTURE::Picture &now);

auto joined(
  const PICTURE::Picture &old, const PICTURE::Picture &now,
  const Vector<Half> &halves) -> PICTURE::Picture;

auto sourced(
  const PICTURE::Picture &before, const PICTURE::Picture &now,
  const Vector<Half> &halves) -> PICTURE::Picture;

auto kin(const PICTURE::Picture &picture, Whole number, PICTURE::Size size)
  -> PICTURE::Layer;

}  // namespace PHOTO::COMPOSITE
