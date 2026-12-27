// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "path.hpp"

namespace PHOTO::PATH {

constexpr double FAR = 1 << 20;

struct Walk {
  Vector<Point> points;
  Vector<Flag> knots;
  Flag closed = true;
};

auto walked(const Line &line, double tolerance) -> Walk;

auto far(Point from, Point to) -> double;

}  // namespace PHOTO::PATH
