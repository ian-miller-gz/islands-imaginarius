// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.cells.hpp"

namespace PHOTO::RECIPE {

struct Grid {
  Whole channel = 0;
  Float angle = 0;
  Float pitch = 1;
};

struct Screen {
  Float cosine = 1, sine = 0, pitch = 1;
  Integer west = 0, north = 0;
  Whole wide = 0;
  Vector<Float> radii;
};

auto turned(const Screen &screen, Float x, Float y) -> Spot;

auto screen(Reader &from, const Grid &grid, const PICTURE::Window &window)
  -> Screen;

}  // namespace PHOTO::RECIPE
