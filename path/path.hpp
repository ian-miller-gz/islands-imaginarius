// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::PATH {

struct Point {
  double x = 0, y = 0;
  auto operator==(const Point &) const -> Flag = default;
};

struct Knot {
  Point at, in, out;
  Flag smooth = false;
  auto operator==(const Knot &) const -> Flag = default;
};

struct Line {
  Vector<Knot> knots;
  Flag closed = true;
  auto operator==(const Line &) const -> Flag = default;
};

struct Path {
  Vector<Line> lines;
  auto operator==(const Path &) const -> Flag = default;
};

struct Loop {
  Vector<Point> points;
  Flag closed = true;
};
using Flat = Vector<Loop>;

struct Turn {
  double a = 1, b = 0, c = 0, d = 1, e = 0, f = 0;
};

auto corner(Point at) -> Knot;

auto aligned(const Knot &knot) -> Flag;

auto turned(Point point, const Turn &turn) -> Point;
auto turned(Path path, const Turn &turn) -> Path;
auto turned(Flat flat, const Turn &turn) -> Flat;

auto flat(const Path &path, double tolerance = 0.05) -> Flat;

auto box(const Flat &flat) -> PICTURE::Window;

}  // namespace PHOTO::PATH
