// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.hpp"

namespace PHOTO::RECIPE::MOSAIC {

struct Axis {
  double from = 0, side = 1, most = 0;
};

struct Run {
  Integer first = 0;
  Vector<Float> parts;
};

struct Line {
  Integer first = 0, from = 0, to = 0;
  Vector<Run> runs;
  Vector<Whole> places;
};

auto line(const Axis &axis, Integer from, Integer to, double step) -> Line;

}  // namespace PHOTO::RECIPE::MOSAIC
