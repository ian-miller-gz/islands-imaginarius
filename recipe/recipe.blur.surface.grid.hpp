// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.blur.surface.hpp"

namespace PHOTO::RECIPE::SURFACE {

constexpr Whole STEPS = 65;
constexpr Float DEEP = 4;

struct Cell {
  Integer first = 0;
  Float part = 0;
};

struct Grid {
  PICTURE::Window cells;
  Integer side = 1;
  Vector<BLUR::Plane> weight, level;
};

auto celled(Integer pixel, Integer side) -> Cell;

auto grid(const Source &from, const Reach &reach, const PICTURE::Window &window)
  -> Grid;

auto read(const Grid &grid, const Cell &x, const Cell &y, Float level) -> Float;

}  // namespace PHOTO::RECIPE::SURFACE
