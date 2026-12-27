// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cmath>

#include "recipe.cells.hpp"

namespace PHOTO::RECIPE {

constexpr Integer REACH = 2;

struct Point {
  Float x = 0, y = 0;
  Lane colour = {};
};

struct Squares {
  Integer west = 0, north = 0;
  Whole wide = 0;
  Vector<Point> points;
};

inline auto square(Integer at, Float cell) -> Integer {
  return Integer(std::floor((Float(at) + 0.5f) / cell));
}

auto nearest(const Squares &all, Float cell, Integer x, Integer y) -> Lane;

}  // namespace PHOTO::RECIPE
