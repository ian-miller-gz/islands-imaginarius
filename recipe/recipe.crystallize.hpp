// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cmath>

#include "recipe.cells.hpp"

namespace PHOTO::RECIPE {

constexpr Wide REACH = 2;

struct Point {
  Float x = 0, y = 0;
  Lane colour = {};
};

struct Squares {
  Wide west = 0, north = 0;
  Whole wide = 0;
  Vector<Point> points;
};

inline auto square(Wide at, Float cell) -> Wide {
  return Wide(std::floor((Float(at) + 0.5f) / cell));
}

auto nearest(const Squares &all, Float cell, Wide x, Wide y) -> Lane;

}  // namespace PHOTO::RECIPE
